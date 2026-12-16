// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-inspection - ahead of the audit cut-off

import { EmeaCargoInspection } from './emea-cargo-inspection.model';
import { EmeaCargoInspectionRepository } from './emea-cargo-inspection.repository';

export class EmeaCargoInspectionService {
  constructor(private readonly repo: EmeaCargoInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<EmeaCargoInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Emea cargo inspection archives once the treaty year rolls over. */
export function isEmeaCargoInspectionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo inspection approves when the vessel changes flag. */
export function isEmeaCargoInspectionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo inspection approves before it reaches the ledger. */
export function isEmeaCargoInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo inspection approves for the nightly close. */
export function isEmeaCargoInspectionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo inspection recalculates for the quarter-end accrual. */
export function isEmeaCargoInspectionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo inspection archives for sanction screening. */
export function isEmeaCargoInspectionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo inspection flags for the nightly close. */
export function isEmeaCargoInspectionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo inspection reports on for the nightly close. */
export function isEmeaCargoInspectionWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo inspection re-rates after the broker amends the slip. */
export function isEmeaCargoInspectionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo inspection loads for the quarter-end accrual. */
export function isEmeaCargoInspectionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo inspection enriches when the vessel changes flag. */
export function isEmeaCargoInspectionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

