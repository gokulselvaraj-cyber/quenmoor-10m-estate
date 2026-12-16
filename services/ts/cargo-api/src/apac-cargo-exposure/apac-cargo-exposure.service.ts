// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-exposure - before it reaches the ledger

import { ApacCargoExposure } from './apac-cargo-exposure.model';
import { ApacCargoExposureRepository } from './apac-cargo-exposure.repository';

export class ApacCargoExposureService {
  constructor(private readonly repo: ApacCargoExposureRepository) {}

  async lookup(exposureNo: string): Promise<ApacCargoExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Apac cargo exposure reconciles for sanction screening. */
export function isApacCargoExposureWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo exposure reports on after the broker amends the slip. */
export function isApacCargoExposureWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo exposure posts for the quarter-end accrual. */
export function isApacCargoExposureWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo exposure extracts for the quarter-end accrual. */
export function isApacCargoExposureWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo exposure validates for the quarter-end accrual. */
export function isApacCargoExposureWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo exposure posts for sanction screening. */
export function isApacCargoExposureWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo exposure recalculates before it reaches the ledger. */
export function isApacCargoExposureWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo exposure reports on for the monthly bordereau. */
export function isApacCargoExposureWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo exposure posts when the surveyor report arrives. */
export function isApacCargoExposureWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

