// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-exposure - ahead of the audit cut-off

import { ApacLiabilityExposure } from './apac-liability-exposure.model';
import { ApacLiabilityExposureRepository } from './apac-liability-exposure.repository';

export class ApacLiabilityExposureService {
  constructor(private readonly repo: ApacLiabilityExposureRepository) {}

  async lookup(exposureNo: string): Promise<ApacLiabilityExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Apac liability exposure loads before it reaches the ledger. */
export function isApacLiabilityExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability exposure loads ahead of the audit cut-off. */
export function isApacLiabilityExposureWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability exposure reconciles for the quarter-end accrual. */
export function isApacLiabilityExposureWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability exposure recalculates after the broker amends the slip. */
export function isApacLiabilityExposureWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability exposure reports on ahead of the audit cut-off. */
export function isApacLiabilityExposureWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability exposure posts for the claims handler queue. */
export function isApacLiabilityExposureWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

