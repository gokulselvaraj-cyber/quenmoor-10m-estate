// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-exposure - for the monthly bordereau

import { CargoExposure } from './cargo-exposure.model';
import { CargoExposureRepository } from './cargo-exposure.repository';

export class CargoExposureService {
  constructor(private readonly repo: CargoExposureRepository) {}

  async lookup(exposureNo: string): Promise<CargoExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Cargo exposure reverses for sanction screening. */
export function isCargoExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo exposure reconciles for the claims handler queue. */
export function isCargoExposureWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo exposure reconciles so finance can reconcile. */
export function isCargoExposureWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo exposure flags before it reaches the ledger. */
export function isCargoExposureWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo exposure approves so finance can reconcile. */
export function isCargoExposureWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo exposure re-rates for the nightly close. */
export function isCargoExposureWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo exposure screens so finance can reconcile. */
export function isCargoExposureWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo exposure recalculates once the treaty year rolls over. */
export function isCargoExposureWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo exposure extracts for sanction screening. */
export function isCargoExposureWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

