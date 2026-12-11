//! Mimalloc's allocator, rewritten in Rust. It has mimalloc's C interface.
#![no_std]
#![deny(unsafe_code)]
#![cfg_attr(feature = "asan", feature(sanitize))]
// Without `std`, only the unstable `#[thread_local]` attribute can hold the thread's record.
#![cfg_attr(
    all(
        not(feature = "std"),
        not(any(
            target_os = "android",
            all(target_os = "macos", not(miri)),
            // The targets this crate supports, all of which have `std`.
            all(any(unix, windows), feature = "std"),
        )),
    ),
    feature(thread_local)
)]

// The thread's record is a `thread_local`, which on stable Rust only `std` can declare.
#[cfg(all(feature = "std", any(unix, windows)))]
extern crate std;

mod arena;
#[forbid(unsafe_code)]
mod bitmap;
#[forbid(unsafe_code)]
mod bits;
#[allow(unsafe_code)]
mod block;
#[allow(unsafe_code)]
mod capi;
#[allow(unsafe_code)]
mod cell;
#[forbid(unsafe_code)]
mod class;
#[allow(unsafe_code)]
mod cpu;
#[forbid(unsafe_code)]
mod free;
#[allow(unsafe_code)]
mod global;
mod heap;
#[forbid(unsafe_code)]
mod huge;
#[forbid(unsafe_code)]
mod inbox;
#[forbid(unsafe_code)]
mod list;
#[forbid(unsafe_code)]
mod lock;
#[forbid(unsafe_code)]
mod map;
#[allow(unsafe_code)]
mod meta;
#[forbid(unsafe_code)]
mod options;
#[forbid(unsafe_code)]
mod orphans;
#[allow(unsafe_code)]
mod os;
mod page;
#[forbid(unsafe_code)]
mod profile;
#[forbid(unsafe_code)]
mod report;
#[forbid(unsafe_code)]
mod run;
#[forbid(unsafe_code)]
mod sample;
#[forbid(unsafe_code)]
mod scavenger;
#[forbid(unsafe_code)]
mod shard;
#[forbid(unsafe_code)]
mod slab;
mod spares;
#[forbid(unsafe_code)]
mod stats;
mod sweep;
#[forbid(unsafe_code)]
mod thread;

pub use capi::*;
pub use global::Global;
pub use options::Opt;
