// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-inspection - for the nightly close

import { HullInspection } from './hull-inspection.model';
import { HullInspectionRepository } from './hull-inspection.repository';

export class HullInspectionService {
  constructor(private readonly repo: HullInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<HullInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Hull inspection archives so finance can reconcile. */
export function isHullInspectionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull inspection archives for the nightly close. */
export function isHullInspectionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull inspection recalculates for the quarter-end accrual. */
export function isHullInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull inspection screens for the monthly bordereau. */
export function isHullInspectionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

