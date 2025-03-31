/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

import { AsyncCallback, Callback, BusinessError } from '@ohos.base';
import type image from '@ohos.multimedia.image';
import type audio from "@ohos.multimedia.audio";

type RejectString = (e: BusinessError<string>) => void;

function businessError<T = void>(c: number, d?: T): BusinessError<T> {
  let err: BusinessError<T> = new BusinessError<T>();
  err.code = c;
  err.data = d ? d : undefined;
  return err;
}

class MediaAniError extends Error {
    code: number;
    constructor(code: number, message: string) {
      super('MediaAniError', message, undefined);
      this.code = code;
    }
}

function isNullish(d: NullishType): boolean {
  return (d === null || d === undefined) ? true : false;
}

export namespace media {
    loadLibrary("media_ani");

    enum StateChangeReason {
        USER = 1,
        BACKGROUND = 2,
    }

    type AVPlayerState = 'idle' | 'initialized' | 'prepared' | 'playing' | 'paused' | 'completed' | 'stopped' | 'released' | 'error';
    type OnAVPlayerStateChangeHandle = (state: AVPlayerState, reason: StateChangeReason) => void;
    

    export native function createAVPlayerAsync(): AVPlayer;
    export function createAVPlayer(): Promise<AVPlayer> {
        return new Promise<AVPlayer>((resolve : (v: AVPlayer) => void, reject: (e: BusinessError<string>) => void) => {
            let cb = ():AVPlayer => { return media.createAVPlayerAsync() };
            taskpool.execute(cb).then((buffer:NullishType): void => {
                if (isNullish(buffer)) {
                    reject(businessError<string>(-1,"Operation failed"));
                } else {
                    resolve(buffer as AVPlayer);
                }
            });
        })
    }

    export function createAVPlayer(callback: AsyncCallback<AVPlayer | undefined, void>): void {
        let cb = (): MediaAniError | AVPlayer => {
            try {
                return media.createAVPlayerAsync();
            } catch(e) {
                return e as MediaAniError;
            }
        } 
        taskpool.execute(cb).then((ret: NullishType): void => {
            if (isNullish(ret)) {
                callback(businessError(0), undefined);
            } else {
                let err = ret as MediaAniError;
                callback(businessError(0), ret as AVPlayer);
            }
        });
    }

    export native function createAVImageGeneratorAsync(): AVImageGenerator;
    export function createAVImageGenerator(): Promise<AVImageGenerator> {
        return new Promise<AVImageGenerator>((resolve : (v: AVImageGenerator) => void, reject: (e: BusinessError<string>) => void) => {
            let cb = ():AVImageGenerator => { return media.createAVImageGeneratorAsync() };
            taskpool.execute(cb).then((buffer:NullishType): void => {
                if (isNullish(buffer)) {
                    reject(businessError<string>(-1, "Operation failed"));
                } else {
                    resolve(buffer as AVImageGenerator);
                }
            })
        })
    }
    
    export function createAVImageGenerator(callback: AsyncCallback<AVImageGenerator | undefined, void>): void {
         let cb = (): MediaAniError | AVImageGenerator => {
            try {
                return media.createAVImageGeneratorAsync();
            } catch(e) {
                return e as MediaAniError;
            }
        }
        taskpool.execute(cb).then((ret: NullishType): void => {
            if (isNullish(ret)) {
                callback(businessError(0), undefined);
            } else {
                let err = ret as MediaAniError;
                callback(businessError(0), ret as AVImageGenerator);
            }
        });
    }

    export interface PixelMapParams {
        width: number;
        height: number;
        colorFormat?: PixelFormat;
    }
    class ParamsInner implements PixelMapParams {
        width: number = 3;
        height: number = 1;
        colorFormat: PixelFormat | undefined;
    }
    export enum AVImageQueryOptions {
        AV_IMAGE_QUERY_NEXT_SYNC,
        AV_IMAGE_QUERY_PREVIOUS_SYNC,
        AV_IMAGE_QUERY_CLOSEST_SYNC,
        AV_IMAGE_QUERY_CLOSEST,
    }
    export enum PixelFormat {
        RGB_565 = 2,
        RGBA_8888 = 3,
        RGB_888 = 5,
    }
    export enum PlaybackSpeed {
        SPEED_FORWARD_0_75_X = 0,
        SPEED_FORWARD_1_00_X = 1,
        SPEED_FORWARD_1_25_X = 2,
        SPEED_FORWARD_1_75_X = 3,
        SPEED_FORWARD_2_00_X = 4,
        SPEED_FORWARD_0_50_X = 5,
        SPEED_FORWARD_1_50_X = 6,
        SPEED_FORWARD_3_00_X = 7,
        SPEED_FORWARD_0_25_X = 8,
        SPEED_FORWARD_0_125_X = 9,
    }
    export enum SeekMode {
        SEEK_NEXT_SYNC = 0,
        SEEK_PREV_SYNC = 1,
        SEEK_CLOSEST = 2,
        SEEK_CONTINUOUS = 3,
    }
    enum MediaType {
        MEDIA_TYPE_AUD = 0,
        MEDIA_TYPE_VID = 1,
        MEDIA_TYPE_SUBTITLE = 2,
    }

    enum MediaDescriptionKey {
        MD_KEY_BITRATE = 'bitrate',
        MD_KEY_FRAME_RATE = 'frame_rate',
    }

    type MediaDescription = Record<string, Object>;
    interface AVFileDescriptor {
        fd: number
        offset?: number
        length?: number
    }
    class AVFileDescriptorHandle implements AVFileDescriptor {
        fd: number = 0;
        offset?: number = 0;
        length?: number = -1;
    }

    export interface AVDataSrcDescriptor {
        fileSize: number;
        callback: (buffer: ArrayBuffer, length: number, pos?: number) => number;
    }

    class AVDataSrcDescriptorHandle implements AVDataSrcDescriptor {
        fileSize: number = 0;
        callback: (buffer: ArrayBuffer, length: number, pos?: number) => number;
    }

    export interface AVPlayer {
        dataSrc?: AVDataSrcDescriptor;
        audioInterruptMode?: audio.InterruptMode;
        loop: boolean;
        prepare(callback: AsyncCallback<void>): void;
        prepare(): Promise<void>;
        pause(callback: AsyncCallback<void>): void;
        pause(): Promise<void>;
        play(callback: AsyncCallback<void>): void;
        play(): Promise<void>;
        reset(callback: AsyncCallback<void>): void;
        reset(): Promise<void>;
        stop(): Promise<void>;
        stop(callback: AsyncCallback<void>): void;
        seek(timeMs: number, mode?: SeekMode): void;
        setVolume(volume: number): void;
        setSpeed(speed: PlaybackSpeed): void;
        on(type: string, callback: OnAVPlayerStateChangeHandle | Callback<number> | Callback<void> | Callback<Array<Number>>): void;
        off(type: string, callback?: OnAVPlayerStateChangeHandle | Callback<number> | Callback<void> | Callback<Array<Number>>): void;
    }

    class AVPlayerHandle implements AVPlayer {
        private nativeAVPlayer: long = 0;
        set dataSrc(des?: AVDataSrcDescriptor) {
            this.setDataSrc(des);
            return;
        }
        override get dataSrc(): AVDataSrcDescriptor {
            return this.getDataSrc();
        }
        set audioInterruptMode(mode?: audio.InterruptMode) {
            this.setAudioInterruptMode(mode);
            return;
        }
        override get audioInterruptMode(): audio.InterruptMode {
            return this.getAudioInterruptMode();
        }
        set loop(isLoop: boolean) {
            this.setLoop(isLoop);
            return;
        }
        override get loop(): boolean {
            return this.getLoop();
        }
        constructor(context:long) {
            if(this.nativeAVPlayer == 0){
                this.nativeAVPlayer = context;
            }
        }
        native setDataSrc(des?: AVDataSrcDescriptor): void;
        native getDataSrc(): AVDataSrcDescriptor;
        native setAudioInterruptMode(mode?: audio.InterruptMode): void;
        native getAudioInterruptMode(): audio.InterruptMode;
        native setLoop(isLoop?: boolean): void;
        native getLoop(): boolean;
        native setSpeed(speed:PlaybackSpeed): void;
        native setVolume(volume: number): void;
        native seekmode(timeMs: number, mode: SeekMode): void;
        native seekWithoutmode(timeMs: number): void;
        seek(timeMs: number, mode?: SeekMode): void {
            if (mode !== undefined) {
                console.log("two args");
                return this.seekmode(timeMs, mode);
            } else {
                console.log("one arg");
                return this.seekWithoutmode(timeMs);
            }
        }

        native prepareSync(): void;
        prepare(): Promise<void> {
            return new Promise<void>((resolve : (v: undefined) => void): void => {
                let cb = (): undefined => { this.prepareSync() };
                taskpool.execute(cb).then((v:NullishType): void => {
                    resolve(undefined);
                })
            })
        }

        prepare(callback: AsyncCallback<void, void>): void {
            let cb = (): MediaAniError | undefined => {
                try{
                    this.prepareSync();
                    return undefined;
                } catch(e) {
                    return e as MediaAniError;
                }
            }
            taskpool.execute(cb).then((ret: NullishType): void => {
                if (isNullish(ret)) {
                    callback(businessError(0), undefined);
                } else {
                    let err = ret as MediaAniError;
                    callback(businessError(0), undefined);
                }
            });
        }

        native pauseSync(): void;
        pause(): Promise<void> {
            return new Promise<void>((resolve : (v: undefined) => void): void => {
                let cb = (): undefined => { this.pauseSync() };
                taskpool.execute(cb).then((v:NullishType): void => {
                    resolve(undefined);
                })
            })
        }

        pause(callback: AsyncCallback<void, void>): void {
            let cb = (): MediaAniError | undefined => {
                try{
                    this.pauseSync();
                    return undefined;
                } catch(e) {
                    return e as MediaAniError;
                }
            }
            taskpool.execute(cb).then((ret: NullishType): void => {
                if (isNullish(ret)) {
                    callback(businessError(0), undefined);
                } else {
                    let err = ret as MediaAniError;
                    callback(businessError(0), undefined);
                }
            });
        }

        native playSync(): void;
        play(): Promise<void> {
            return new Promise<void>((resolve : (v: undefined) => void): void => {
                let cb = (): undefined => { this.playSync() };
                taskpool.execute(cb).then((v:NullishType): void => {
                    resolve(undefined);
                })
            })
        }

        play(callback: AsyncCallback<void, void>):void{
            let cb = (): MediaAniError | undefined => {
                try{
                    this.playSync();
                    return undefined;
                } catch(e) {
                    return e as MediaAniError;
                }
            }
            taskpool.execute(cb).then((ret: NullishType): void => {
                if (isNullish(ret)) {
                callback(businessError(0), undefined);
                } else {
                let err = ret as MediaAniError;
                callback(businessError(0), undefined);
                }
            });
        }

        native resetSync():void;
        reset(): Promise<void> {
            return new Promise<void>((resolve : (v: undefined) => void): void => {
                let cb = (): undefined => { this.resetSync() };
                taskpool.execute(cb).then((v:NullishType): void => {
                    resolve(undefined);
                })
            })
        }

        reset(callback: AsyncCallback<void, void>): void {
           let cb = (): MediaAniError | undefined => {
                try{
                    this.resetSync();
                    return undefined;
                } catch(e) {
                    return e as MediaAniError;
                }
            }
            taskpool.execute(cb).then((ret: NullishType): void => {
                if (isNullish(ret)) {
                    callback(businessError(0), undefined);
                } else {
                    let err = ret as MediaAniError;
                    callback(businessError(0), undefined);
                }
            });
        }

        native stopSync(): void;
        stop(): Promise<void> {
            return new Promise<void>((resolve : (v: undefined) => void): void => {
                let cb = (): undefined => { this.stopSync() };
                taskpool.execute(cb).then((v:NullishType): void => {
                    resolve(undefined);
                })
            })
        }

        stop(callback: AsyncCallback<void, void>): void {
            let cb = (): MediaAniError | undefined => {
                try{
                    this.stopSync();
                    return undefined;
                } catch(e) {
                    return e as MediaAniError;
                }
            }
            taskpool.execute(cb).then((ret: NullishType): void => {
                if (isNullish(ret)) {
                    callback(businessError(0), undefined);
                } else {
                    let err = ret as MediaAniError;
                    callback(businessError(0), undefined);
                }
            });
        }

        native on(type: string, callback: OnAVPlayerStateChangeHandle | Callback<number> | Callback<void> | Callback<Array<Number>>): void;
        native off(type: string, callback?: OnAVPlayerStateChangeHandle | Callback<number> | Callback<void> | Callback<Array<Number>>): void;
    }
    export interface AVImageGenerator {
        release(callback: AsyncCallback<void>): void;
        release(): Promise<void>;
        fetchFrameByTime(timeUs: number, options: AVImageQueryOptions, param: PixelMapParams,
            callback: AsyncCallback<image.PixelMap | undefined>): void;
        fetchFrameByTime(timeUs: number, options: AVImageQueryOptions, param: PixelMapParams): Promise<image.PixelMap>;
    }

    export class AVImageGeneratorHandle implements AVImageGenerator {
        private nativeAVImageGenerator: long = 0;

        constructor(context:long) {
            if (this.nativeAVImageGenerator == 0) {
                this.nativeAVImageGenerator = context;
            }
        }

        native releaseAsync(): void;
        release(): Promise<void> {
            return new Promise<void>((resolve: (v: undefined) => void): void => {
                let cb = (): undefined => { this.releaseAsync() };
                taskpool.execute(cb).then((v: NullishType): void => {
                    resolve(undefined);
                });
            });
        }
        release(callback: AsyncCallback<void>): void {
            let cb = (): MediaAniError | undefined => {
                try {
                    this.releaseAsync();
                    return undefined;
                } catch(e) {
                    return e as MediaAniError;
                }
            }
            taskpool.execute(cb).then((ret: NullishType): void => {
                if (isNullish(ret)) {
                    callback(businessError(0), undefined);
                } else {
                    let err = ret as MediaAniError;
                    callback(businessError(0), undefined);
                }
            });
        }

        native fetchFrameByTimeAsync(timeUs: number, options: AVImageQueryOptions, param: PixelMapParams): image.PixelMap;
        fetchFrameByTime(timeUs: number, options: AVImageQueryOptions, param: PixelMapParams): Promise<image.PixelMap> {
            return new Promise<image.PixelMap>((resolve : (v: image.PixelMap) => void, reject: RejectString) => { 
                let cb = (): image.PixelMap => { return this.fetchFrameByTimeAsync(timeUs, options, param) };
                taskpool.execute(cb).then((buffer: NullishType): void => {
                    if (isNullish(buffer)) {
                        reject(businessError<string>(-1, "Operation failed"));
                    } else {
                        resolve(buffer as image.PixelMap);
                    }
                })
            })
        }
        
        fetchFrameByTime(timeUs: number, options: AVImageQueryOptions, param: PixelMapParams, callback: AsyncCallback<image.PixelMap | undefined>): void {
            let cb = (): MediaAniError | image.PixelMap => {
                try{
                    return this.fetchFrameByTimeAsync(timeUs, options, param);
                } catch(e) {
                    return e as MediaAniError;
                }
            }
            taskpool.execute(cb).then((ret: NullishType): void => {
                if (isNullish(ret)) {
                    callback(businessError(0), undefined);
                } else {
                    let err = ret as MediaAniError;
                    callback(businessError(0), ret as image.PixelMap);
                }
            });
        }
    }
}
    