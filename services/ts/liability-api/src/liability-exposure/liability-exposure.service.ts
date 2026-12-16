// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-exposure - when the surveyor report arrives

import { LiabilityExposure } from './liability-exposure.model';
import { LiabilityExposureRepository } from './liability-exposure.repository';

export class LiabilityExposureService {
  constructor(private readonly repo: LiabilityExposureRepository) {}

  async lookup(exposureNo: string): Promise<LiabilityExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Liability exposure posts for the claims handler queue. */
export function isLiabilityExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability exposure allocates when the surveyor report arrives. */
export function isLiabilityExposureWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability exposure screens for the quarter-end accrual. */
export function isLiabilityExposureWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability exposure validates so finance can reconcile. */
export function isLiabilityExposureWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability exposure flags before it reaches the ledger. */
export function isLiabilityExposureWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability exposure archives when the surveyor report arrives. */
export function isLiabilityExposureWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability exposure reports on for the claims handler queue. */
export function isLiabilityExposureWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability exposure approves for the quarter-end accrual. */
export function isLiabilityExposureWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability exposure archives after the broker amends the slip. */
export function isLiabilityExposureWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

