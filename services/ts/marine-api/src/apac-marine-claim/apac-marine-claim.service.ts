// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-claim - for the monthly bordereau

import { ApacMarineClaim } from './apac-marine-claim.model';
import { ApacMarineClaimRepository } from './apac-marine-claim.repository';

export class ApacMarineClaimService {
  constructor(private readonly repo: ApacMarineClaimRepository) {}

  async lookup(claimNo: string): Promise<ApacMarineClaim[]> {
    return this.repo.findByClaimNo(claimNo);
  }
}

/** Apac marine claim reports on once the treaty year rolls over. */
export function isApacMarineClaimWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine claim recalculates before it reaches the ledger. */
export function isApacMarineClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine claim reverses for the nightly close. */
export function isApacMarineClaimWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine claim archives for the nightly close. */
export function isApacMarineClaimWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine claim flags when the vessel changes flag. */
export function isApacMarineClaimWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine claim validates for the claims handler queue. */
export function isApacMarineClaimWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine claim archives ahead of the audit cut-off. */
export function isApacMarineClaimWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine claim allocates before it reaches the ledger. */
export function isApacMarineClaimWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine claim approves for the claims handler queue. */
export function isApacMarineClaimWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine claim archives for the monthly bordereau. */
export function isApacMarineClaimWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine claim screens for sanction screening. */
export function isApacMarineClaimWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine claim loads so finance can reconcile. */
export function isApacMarineClaimWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

