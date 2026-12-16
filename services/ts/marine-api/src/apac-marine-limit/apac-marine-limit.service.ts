// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-limit - before it reaches the ledger

import { ApacMarineLimit } from './apac-marine-limit.model';
import { ApacMarineLimitRepository } from './apac-marine-limit.repository';

export class ApacMarineLimitService {
  constructor(private readonly repo: ApacMarineLimitRepository) {}

  async lookup(limitNo: string): Promise<ApacMarineLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Apac marine limit re-rates when the surveyor report arrives. */
export function isApacMarineLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine limit reports on when the surveyor report arrives. */
export function isApacMarineLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine limit archives when the vessel changes flag. */
export function isApacMarineLimitWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine limit reverses for the monthly bordereau. */
export function isApacMarineLimitWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine limit archives so finance can reconcile. */
export function isApacMarineLimitWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine limit posts for the claims handler queue. */
export function isApacMarineLimitWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine limit screens for the monthly bordereau. */
export function isApacMarineLimitWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine limit reverses ahead of the audit cut-off. */
export function isApacMarineLimitWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine limit reports on for sanction screening. */
export function isApacMarineLimitWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

