// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-inspection - ahead of the audit cut-off

import { CargoInspection } from './cargo-inspection.model';
import { CargoInspectionRepository } from './cargo-inspection.repository';

export class CargoInspectionService {
  constructor(private readonly repo: CargoInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<CargoInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Cargo inspection re-rates for the nightly close. */
export function isCargoInspectionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo inspection archives when the vessel changes flag. */
export function isCargoInspectionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo inspection flags for the claims handler queue. */
export function isCargoInspectionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo inspection screens so finance can reconcile. */
export function isCargoInspectionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo inspection allocates for the monthly bordereau. */
export function isCargoInspectionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo inspection validates for sanction screening. */
export function isCargoInspectionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo inspection recalculates for the quarter-end accrual. */
export function isCargoInspectionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

