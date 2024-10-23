/*
 * Copyright (C) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "shader_pass_rotate.h"
#include "shader_pass.h"
#include "shader_pass_surface.h"
#include "render/graphics/graphics_render_engine.h"
#include "shader_pass_program.h"
#include "render_mesh.h"
#include "media_log.h"

namespace OHOS {
namespace Media {
namespace {
constexpr OHOS::HiviewDFX::HiLogLabel LABEL = {LOG_CORE, LOG_DOMAIN_VIDEOEDITOR, "VideoEditorRender"};
}

constexpr const char* SURFACE_VERTEX_SHADER_CODE = "uniform mat4 uTexMatrix;\n"
    "attribute vec4 aPosition;\n"
    "attribute vec4 aTextureCoord;\n"
    "varying vec2 vTextureCoord;\n"
    "void main() {\n"
    "    gl_Position = aPosition;\n"
    "    vTextureCoord = (uTexMatrix * vec4(aTextureCoord.xy, 0.0, 1.0)).xy;\n"
    "}\n";

constexpr const char* SURFACE_ROTATE_FRAGMENT_SHADER_CODE =
    "precision mediump float;\n"
    "varying vec2 vTextureCoord;\n"
    "uniform sampler2D sTexture;\n"
    "void main() {\n"
    "    gl_FragColor = texture2D(sTexture, vTextureCoord);\n"
    "}\n";

ShaderPassRotate::ShaderPassRotate(RenderContext* context)
    : ShaderPass(context, SURFACE_VERTEX_SHADER_CODE, SURFACE_ROTATE_FRAGMENT_SHADER_CODE, DEFAULT_VERTEX_DATA)
{
    renderEffectData_ = std::make_shared<SurfaceData>();
}

ShaderPassRotate::~ShaderPassRotate() {}

SurfaceDataPtr ShaderPassRotate::GetRenderEffectData()
{
    return std::static_pointer_cast<SurfaceData>(renderEffectData_);
}

RenderTexturePtr ShaderPassRotate::Render()
{
    if (shader_ == nullptr) {
        shader_ = std::make_shared<ShaderPassProgram>(context_, vertexShaderCode_, fragmentShaderCode_);
    }
    auto outputTex = std::make_shared<RenderTexture>(context_, renderEffectData_->outputWidth_,
        renderEffectData_->outputHeight_, GL_RGBA8);
    if (!outputTex->Init()) {
        MEDIA_LOGE("init RenderTexture object failed.");
        return nullptr;
    }
    glBindFramebuffer(GL_FRAMEBUFFER, fbo_);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, outputTex->GetTextureId(), 0);
    glClearColor(0, 0, 0, 0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    glViewport(0, 0, renderEffectData_->outputWidth_, renderEffectData_->outputHeight_);
    shader_->Bind();
    if (renderMesh_ != nullptr) {
        renderMesh_->Bind(shader_->GetShader());
    }
    PreDraw();
    glDrawArrays(renderMesh_->primitiveType_, 0, renderMesh_->vertexNum_);
    PostDraw();
    shader_->Unbind();
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, 0, 0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    return outputTex;
}

void ShaderPassRotate::PreDraw()
{
    SurfaceDataPtr surfaceData = std::static_pointer_cast<SurfaceData>(renderEffectData_);
    if (shader_) {
        shader_->BindTexture("sTexture", 0, surfaceData->inputTexture_->GetTextureId());
        shader_->SetMat4("uTexMatrix", surfaceData->uTexMatrix);
    }
}

void ShaderPassRotate::PostDraw()
{
    SurfaceDataPtr surfaceData = std::static_pointer_cast<SurfaceData>(renderEffectData_);
    if (surfaceData->inputTexture_ != nullptr) {
        shader_->UnBindTexture(0);
        surfaceData->inputTexture_.reset();
    }
}
}
}