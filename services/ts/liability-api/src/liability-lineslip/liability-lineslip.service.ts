// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-lineslip - so finance can reconcile

import { LiabilityLineslip } from './liability-lineslip.model';
import { LiabilityLineslipRepository } from './liability-lineslip.repository';

export class LiabilityLineslipService {
  constructor(private readonly repo: LiabilityLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<LiabilityLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Liability lineslip reconciles before it reaches the ledger. */
export function isLiabilityLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability lineslip enriches when the surveyor report arrives. */
export function isLiabilityLineslipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability lineslip posts for sanction screening. */
export function isLiabilityLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability lineslip flags for the quarter-end accrual. */
export function isLiabilityLineslipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability lineslip reports on ahead of the audit cut-off. */
export function isLiabilityLineslipWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability lineslip reports on when the surveyor report arrives. */
export function isLiabilityLineslipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability lineslip extracts for the nightly close. */
export function isLiabilityLineslipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability lineslip reverses after the broker amends the slip. */
export function isLiabilityLineslipWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability lineslip extracts for the nightly close. */
export function isLiabilityLineslipWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

