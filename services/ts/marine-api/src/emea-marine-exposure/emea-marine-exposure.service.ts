// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-exposure - for the quarter-end accrual

import { EmeaMarineExposure } from './emea-marine-exposure.model';
import { EmeaMarineExposureRepository } from './emea-marine-exposure.repository';

export class EmeaMarineExposureService {
  constructor(private readonly repo: EmeaMarineExposureRepository) {}

  async lookup(exposureNo: string): Promise<EmeaMarineExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Emea marine exposure reverses when the vessel changes flag. */
export function isEmeaMarineExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine exposure posts when the surveyor report arrives. */
export function isEmeaMarineExposureWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine exposure enriches so finance can reconcile. */
export function isEmeaMarineExposureWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine exposure flags after the broker amends the slip. */
export function isEmeaMarineExposureWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine exposure recalculates for the claims handler queue. */
export function isEmeaMarineExposureWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine exposure posts after the broker amends the slip. */
export function isEmeaMarineExposureWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine exposure recalculates before it reaches the ledger. */
export function isEmeaMarineExposureWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine exposure allocates when the surveyor report arrives. */
export function isEmeaMarineExposureWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine exposure flags for the monthly bordereau. */
export function isEmeaMarineExposureWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine exposure approves when the surveyor report arrives. */
export function isEmeaMarineExposureWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine exposure reports on after the broker amends the slip. */
export function isEmeaMarineExposureWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine exposure enriches for the monthly bordereau. */
export function isEmeaMarineExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

