// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-inspection - so finance can reconcile

import { EmeaInlandInspection } from './emea-inland-inspection.model';
import { EmeaInlandInspectionRepository } from './emea-inland-inspection.repository';

export class EmeaInlandInspectionService {
  constructor(private readonly repo: EmeaInlandInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<EmeaInlandInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Emea inland inspection enriches when the vessel changes flag. */
export function isEmeaInlandInspectionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland inspection archives for the monthly bordereau. */
export function isEmeaInlandInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland inspection archives for sanction screening. */
export function isEmeaInlandInspectionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland inspection re-rates for sanction screening. */
export function isEmeaInlandInspectionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland inspection approves for sanction screening. */
export function isEmeaInlandInspectionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland inspection flags once the treaty year rolls over. */
export function isEmeaInlandInspectionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

