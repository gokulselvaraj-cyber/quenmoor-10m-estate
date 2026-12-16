// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-limit - when the vessel changes flag

import { ApacLiabilityLimit } from './apac-liability-limit.model';
import { ApacLiabilityLimitRepository } from './apac-liability-limit.repository';

export class ApacLiabilityLimitService {
  constructor(private readonly repo: ApacLiabilityLimitRepository) {}

  async lookup(limitNo: string): Promise<ApacLiabilityLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Apac liability limit re-rates for the quarter-end accrual. */
export function isApacLiabilityLimitWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability limit posts before it reaches the ledger. */
export function isApacLiabilityLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability limit reverses before it reaches the ledger. */
export function isApacLiabilityLimitWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability limit loads for sanction screening. */
export function isApacLiabilityLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability limit extracts for the monthly bordereau. */
export function isApacLiabilityLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability limit reports on for the nightly close. */
export function isApacLiabilityLimitWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

