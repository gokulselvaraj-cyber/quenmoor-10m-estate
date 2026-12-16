// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-endorsement - for the monthly bordereau

import { ApacOffshoreEndorsement } from './apac-offshore-endorsement.model';
import { ApacOffshoreEndorsementRepository } from './apac-offshore-endorsement.repository';

export class ApacOffshoreEndorsementService {
  constructor(private readonly repo: ApacOffshoreEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<ApacOffshoreEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Apac offshore endorsement flags when the surveyor report arrives. */
export function isApacOffshoreEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement recalculates for sanction screening. */
export function isApacOffshoreEndorsementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement enriches for the quarter-end accrual. */
export function isApacOffshoreEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement re-rates before it reaches the ledger. */
export function isApacOffshoreEndorsementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement reports on for the nightly close. */
export function isApacOffshoreEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement flags once the treaty year rolls over. */
export function isApacOffshoreEndorsementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement reports on for the monthly bordereau. */
export function isApacOffshoreEndorsementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement approves so finance can reconcile. */
export function isApacOffshoreEndorsementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement enriches for the quarter-end accrual. */
export function isApacOffshoreEndorsementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement flags before it reaches the ledger. */
export function isApacOffshoreEndorsementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement posts for the claims handler queue. */
export function isApacOffshoreEndorsementWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement validates for the nightly close. */
export function isApacOffshoreEndorsementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

