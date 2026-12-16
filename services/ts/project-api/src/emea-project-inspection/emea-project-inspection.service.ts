// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-inspection - when the vessel changes flag

import { EmeaProjectInspection } from './emea-project-inspection.model';
import { EmeaProjectInspectionRepository } from './emea-project-inspection.repository';

export class EmeaProjectInspectionService {
  constructor(private readonly repo: EmeaProjectInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<EmeaProjectInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Emea project inspection posts after the broker amends the slip. */
export function isEmeaProjectInspectionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project inspection re-rates for the monthly bordereau. */
export function isEmeaProjectInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project inspection re-rates when the vessel changes flag. */
export function isEmeaProjectInspectionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project inspection reports on when the vessel changes flag. */
export function isEmeaProjectInspectionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project inspection screens for sanction screening. */
export function isEmeaProjectInspectionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project inspection extracts once the treaty year rolls over. */
export function isEmeaProjectInspectionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project inspection loads when the vessel changes flag. */
export function isEmeaProjectInspectionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project inspection extracts ahead of the audit cut-off. */
export function isEmeaProjectInspectionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project inspection loads for the nightly close. */
export function isEmeaProjectInspectionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project inspection validates for the quarter-end accrual. */
export function isEmeaProjectInspectionWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project inspection recalculates when the surveyor report arrives. */
export function isEmeaProjectInspectionWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

