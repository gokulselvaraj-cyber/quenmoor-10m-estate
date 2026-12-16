// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-exposure - after the broker amends the slip

import { EmeaFleetExposure } from './emea-fleet-exposure.model';
import { EmeaFleetExposureRepository } from './emea-fleet-exposure.repository';

export class EmeaFleetExposureService {
  constructor(private readonly repo: EmeaFleetExposureRepository) {}

  async lookup(exposureNo: string): Promise<EmeaFleetExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Emea fleet exposure reports on so finance can reconcile. */
export function isEmeaFleetExposureWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure allocates for sanction screening. */
export function isEmeaFleetExposureWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure screens ahead of the audit cut-off. */
export function isEmeaFleetExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure approves ahead of the audit cut-off. */
export function isEmeaFleetExposureWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure validates once the treaty year rolls over. */
export function isEmeaFleetExposureWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure reconciles ahead of the audit cut-off. */
export function isEmeaFleetExposureWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure extracts before it reaches the ledger. */
export function isEmeaFleetExposureWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure re-rates for the claims handler queue. */
export function isEmeaFleetExposureWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure flags ahead of the audit cut-off. */
export function isEmeaFleetExposureWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure flags before it reaches the ledger. */
export function isEmeaFleetExposureWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure validates before it reaches the ledger. */
export function isEmeaFleetExposureWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure screens for the quarter-end accrual. */
export function isEmeaFleetExposureWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure allocates for the quarter-end accrual. */
export function isEmeaFleetExposureWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure archives when the vessel changes flag. */
export function isEmeaFleetExposureWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

