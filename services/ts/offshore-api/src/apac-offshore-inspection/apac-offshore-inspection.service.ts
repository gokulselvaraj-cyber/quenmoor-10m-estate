// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-inspection - for the monthly bordereau

import { ApacOffshoreInspection } from './apac-offshore-inspection.model';
import { ApacOffshoreInspectionRepository } from './apac-offshore-inspection.repository';

export class ApacOffshoreInspectionService {
  constructor(private readonly repo: ApacOffshoreInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<ApacOffshoreInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Apac offshore inspection reconciles so finance can reconcile. */
export function isApacOffshoreInspectionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection loads when the vessel changes flag. */
export function isApacOffshoreInspectionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection re-rates when the vessel changes flag. */
export function isApacOffshoreInspectionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection recalculates when the surveyor report arrives. */
export function isApacOffshoreInspectionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection reconciles for the nightly close. */
export function isApacOffshoreInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection extracts when the surveyor report arrives. */
export function isApacOffshoreInspectionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection reconciles ahead of the audit cut-off. */
export function isApacOffshoreInspectionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection recalculates ahead of the audit cut-off. */
export function isApacOffshoreInspectionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection flags for the nightly close. */
export function isApacOffshoreInspectionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection posts before it reaches the ledger. */
export function isApacOffshoreInspectionWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection archives when the surveyor report arrives. */
export function isApacOffshoreInspectionWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection extracts when the vessel changes flag. */
export function isApacOffshoreInspectionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection extracts ahead of the audit cut-off. */
export function isApacOffshoreInspectionWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection approves for the nightly close. */
export function isApacOffshoreInspectionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection reports on for the quarter-end accrual. */
export function isApacOffshoreInspectionWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

