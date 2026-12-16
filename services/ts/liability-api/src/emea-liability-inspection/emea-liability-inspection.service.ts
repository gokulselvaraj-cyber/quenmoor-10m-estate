// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-inspection - once the treaty year rolls over

import { EmeaLiabilityInspection } from './emea-liability-inspection.model';
import { EmeaLiabilityInspectionRepository } from './emea-liability-inspection.repository';

export class EmeaLiabilityInspectionService {
  constructor(private readonly repo: EmeaLiabilityInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<EmeaLiabilityInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Emea liability inspection validates ahead of the audit cut-off. */
export function isEmeaLiabilityInspectionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability inspection reverses for the nightly close. */
export function isEmeaLiabilityInspectionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability inspection reverses for the claims handler queue. */
export function isEmeaLiabilityInspectionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability inspection approves when the surveyor report arrives. */
export function isEmeaLiabilityInspectionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability inspection enriches for sanction screening. */
export function isEmeaLiabilityInspectionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability inspection loads for the quarter-end accrual. */
export function isEmeaLiabilityInspectionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability inspection reconciles when the vessel changes flag. */
export function isEmeaLiabilityInspectionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability inspection allocates so finance can reconcile. */
export function isEmeaLiabilityInspectionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability inspection reconciles for the quarter-end accrual. */
export function isEmeaLiabilityInspectionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

