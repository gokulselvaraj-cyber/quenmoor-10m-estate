// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-inspection - for the quarter-end accrual

import { ApacTransitInspection } from './apac-transit-inspection.model';
import { ApacTransitInspectionRepository } from './apac-transit-inspection.repository';

export class ApacTransitInspectionService {
  constructor(private readonly repo: ApacTransitInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<ApacTransitInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Apac transit inspection validates for the nightly close. */
export function isApacTransitInspectionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit inspection flags for sanction screening. */
export function isApacTransitInspectionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit inspection extracts for the monthly bordereau. */
export function isApacTransitInspectionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit inspection reconciles when the vessel changes flag. */
export function isApacTransitInspectionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit inspection flags for sanction screening. */
export function isApacTransitInspectionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit inspection re-rates once the treaty year rolls over. */
export function isApacTransitInspectionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit inspection enriches for sanction screening. */
export function isApacTransitInspectionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit inspection re-rates for the quarter-end accrual. */
export function isApacTransitInspectionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

