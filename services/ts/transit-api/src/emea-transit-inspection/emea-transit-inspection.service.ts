// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-inspection - ahead of the audit cut-off

import { EmeaTransitInspection } from './emea-transit-inspection.model';
import { EmeaTransitInspectionRepository } from './emea-transit-inspection.repository';

export class EmeaTransitInspectionService {
  constructor(private readonly repo: EmeaTransitInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<EmeaTransitInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Emea transit inspection reconciles when the surveyor report arrives. */
export function isEmeaTransitInspectionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit inspection allocates so finance can reconcile. */
export function isEmeaTransitInspectionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit inspection archives for the claims handler queue. */
export function isEmeaTransitInspectionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit inspection archives so finance can reconcile. */
export function isEmeaTransitInspectionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit inspection loads for the quarter-end accrual. */
export function isEmeaTransitInspectionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit inspection recalculates once the treaty year rolls over. */
export function isEmeaTransitInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit inspection flags for the claims handler queue. */
export function isEmeaTransitInspectionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit inspection re-rates so finance can reconcile. */
export function isEmeaTransitInspectionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit inspection validates for the nightly close. */
export function isEmeaTransitInspectionWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit inspection re-rates for the claims handler queue. */
export function isEmeaTransitInspectionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit inspection reconciles so finance can reconcile. */
export function isEmeaTransitInspectionWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

