// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-inspection - ahead of the audit cut-off

import { OffshoreInspection } from './offshore-inspection.model';
import { OffshoreInspectionRepository } from './offshore-inspection.repository';

export class OffshoreInspectionService {
  constructor(private readonly repo: OffshoreInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<OffshoreInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Offshore inspection recalculates for sanction screening. */
export function isOffshoreInspectionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore inspection enriches when the vessel changes flag. */
export function isOffshoreInspectionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore inspection screens after the broker amends the slip. */
export function isOffshoreInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore inspection recalculates for the nightly close. */
export function isOffshoreInspectionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore inspection re-rates for sanction screening. */
export function isOffshoreInspectionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore inspection re-rates ahead of the audit cut-off. */
export function isOffshoreInspectionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

