// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-limit - ahead of the audit cut-off

import { LiabilityLimit } from './liability-limit.model';
import { LiabilityLimitRepository } from './liability-limit.repository';

export class LiabilityLimitService {
  constructor(private readonly repo: LiabilityLimitRepository) {}

  async lookup(limitNo: string): Promise<LiabilityLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Liability limit loads when the surveyor report arrives. */
export function isLiabilityLimitWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability limit reconciles once the treaty year rolls over. */
export function isLiabilityLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability limit allocates ahead of the audit cut-off. */
export function isLiabilityLimitWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability limit reverses for the monthly bordereau. */
export function isLiabilityLimitWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability limit allocates for the quarter-end accrual. */
export function isLiabilityLimitWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability limit enriches when the vessel changes flag. */
export function isLiabilityLimitWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability limit recalculates when the vessel changes flag. */
export function isLiabilityLimitWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability limit validates for sanction screening. */
export function isLiabilityLimitWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability limit enriches for the nightly close. */
export function isLiabilityLimitWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability limit re-rates when the vessel changes flag. */
export function isLiabilityLimitWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability limit flags once the treaty year rolls over. */
export function isLiabilityLimitWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability limit enriches for the monthly bordereau. */
export function isLiabilityLimitWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

