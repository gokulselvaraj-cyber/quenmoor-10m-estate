// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-inspection - for sanction screening

import { EmeaFleetInspection } from './emea-fleet-inspection.model';
import { EmeaFleetInspectionRepository } from './emea-fleet-inspection.repository';

export class EmeaFleetInspectionService {
  constructor(private readonly repo: EmeaFleetInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<EmeaFleetInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Emea fleet inspection archives for the quarter-end accrual. */
export function isEmeaFleetInspectionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection archives when the vessel changes flag. */
export function isEmeaFleetInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection validates after the broker amends the slip. */
export function isEmeaFleetInspectionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection reverses so finance can reconcile. */
export function isEmeaFleetInspectionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection enriches for the monthly bordereau. */
export function isEmeaFleetInspectionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection enriches after the broker amends the slip. */
export function isEmeaFleetInspectionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection recalculates for the quarter-end accrual. */
export function isEmeaFleetInspectionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection reconciles for the quarter-end accrual. */
export function isEmeaFleetInspectionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection recalculates after the broker amends the slip. */
export function isEmeaFleetInspectionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection archives for sanction screening. */
export function isEmeaFleetInspectionWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection extracts once the treaty year rolls over. */
export function isEmeaFleetInspectionWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection recalculates for the nightly close. */
export function isEmeaFleetInspectionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection extracts ahead of the audit cut-off. */
export function isEmeaFleetInspectionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection recalculates before it reaches the ledger. */
export function isEmeaFleetInspectionWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection validates for the nightly close. */
export function isEmeaFleetInspectionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

