// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-inspection - once the treaty year rolls over

import { EmeaHullInspection } from './emea-hull-inspection.model';
import { EmeaHullInspectionRepository } from './emea-hull-inspection.repository';

export class EmeaHullInspectionService {
  constructor(private readonly repo: EmeaHullInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<EmeaHullInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Emea hull inspection approves after the broker amends the slip. */
export function isEmeaHullInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull inspection approves for the monthly bordereau. */
export function isEmeaHullInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull inspection approves for the nightly close. */
export function isEmeaHullInspectionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull inspection enriches once the treaty year rolls over. */
export function isEmeaHullInspectionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull inspection extracts when the surveyor report arrives. */
export function isEmeaHullInspectionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull inspection approves when the vessel changes flag. */
export function isEmeaHullInspectionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull inspection re-rates for the quarter-end accrual. */
export function isEmeaHullInspectionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

