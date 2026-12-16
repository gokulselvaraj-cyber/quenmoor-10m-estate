// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-inspection - so finance can reconcile

import { ApacProjectInspection } from './apac-project-inspection.model';
import { ApacProjectInspectionRepository } from './apac-project-inspection.repository';

export class ApacProjectInspectionService {
  constructor(private readonly repo: ApacProjectInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<ApacProjectInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Apac project inspection screens after the broker amends the slip. */
export function isApacProjectInspectionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project inspection re-rates before it reaches the ledger. */
export function isApacProjectInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project inspection posts when the vessel changes flag. */
export function isApacProjectInspectionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project inspection posts for the claims handler queue. */
export function isApacProjectInspectionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project inspection re-rates for sanction screening. */
export function isApacProjectInspectionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project inspection approves once the treaty year rolls over. */
export function isApacProjectInspectionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project inspection recalculates so finance can reconcile. */
export function isApacProjectInspectionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project inspection archives for sanction screening. */
export function isApacProjectInspectionWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project inspection reports on for the monthly bordereau. */
export function isApacProjectInspectionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

