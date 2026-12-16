// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-inspection - ahead of the audit cut-off

import { EmeaOffshoreInspection } from './emea-offshore-inspection.model';
import { EmeaOffshoreInspectionRepository } from './emea-offshore-inspection.repository';

export class EmeaOffshoreInspectionService {
  constructor(private readonly repo: EmeaOffshoreInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<EmeaOffshoreInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Emea offshore inspection approves once the treaty year rolls over. */
export function isEmeaOffshoreInspectionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection posts once the treaty year rolls over. */
export function isEmeaOffshoreInspectionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection enriches once the treaty year rolls over. */
export function isEmeaOffshoreInspectionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection enriches so finance can reconcile. */
export function isEmeaOffshoreInspectionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection flags before it reaches the ledger. */
export function isEmeaOffshoreInspectionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection approves ahead of the audit cut-off. */
export function isEmeaOffshoreInspectionWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection reconciles before it reaches the ledger. */
export function isEmeaOffshoreInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection extracts once the treaty year rolls over. */
export function isEmeaOffshoreInspectionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection recalculates for the claims handler queue. */
export function isEmeaOffshoreInspectionWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection reconciles for the claims handler queue. */
export function isEmeaOffshoreInspectionWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

