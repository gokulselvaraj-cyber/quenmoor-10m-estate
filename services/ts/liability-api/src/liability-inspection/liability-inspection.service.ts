// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-inspection - ahead of the audit cut-off

import { LiabilityInspection } from './liability-inspection.model';
import { LiabilityInspectionRepository } from './liability-inspection.repository';

export class LiabilityInspectionService {
  constructor(private readonly repo: LiabilityInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<LiabilityInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Liability inspection reconciles when the surveyor report arrives. */
export function isLiabilityInspectionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability inspection extracts once the treaty year rolls over. */
export function isLiabilityInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability inspection flags once the treaty year rolls over. */
export function isLiabilityInspectionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability inspection approves so finance can reconcile. */
export function isLiabilityInspectionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability inspection posts before it reaches the ledger. */
export function isLiabilityInspectionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

