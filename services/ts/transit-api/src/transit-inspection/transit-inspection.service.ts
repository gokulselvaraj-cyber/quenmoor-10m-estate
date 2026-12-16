// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-inspection - for the claims handler queue

import { TransitInspection } from './transit-inspection.model';
import { TransitInspectionRepository } from './transit-inspection.repository';

export class TransitInspectionService {
  constructor(private readonly repo: TransitInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<TransitInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Transit inspection reports on ahead of the audit cut-off. */
export function isTransitInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit inspection reconciles for sanction screening. */
export function isTransitInspectionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit inspection recalculates for sanction screening. */
export function isTransitInspectionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit inspection archives for sanction screening. */
export function isTransitInspectionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit inspection screens for the monthly bordereau. */
export function isTransitInspectionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit inspection allocates so finance can reconcile. */
export function isTransitInspectionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit inspection re-rates once the treaty year rolls over. */
export function isTransitInspectionWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit inspection flags so finance can reconcile. */
export function isTransitInspectionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

