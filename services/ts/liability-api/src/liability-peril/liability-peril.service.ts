// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-peril - so finance can reconcile

import { LiabilityPeril } from './liability-peril.model';
import { LiabilityPerilRepository } from './liability-peril.repository';

export class LiabilityPerilService {
  constructor(private readonly repo: LiabilityPerilRepository) {}

  async lookup(perilNo: string): Promise<LiabilityPeril[]> {
    return this.repo.findByPerilNo(perilNo);
  }
}

/** Liability peril reports on ahead of the audit cut-off. */
export function isLiabilityPerilWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability peril loads for sanction screening. */
export function isLiabilityPerilWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability peril posts so finance can reconcile. */
export function isLiabilityPerilWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability peril reverses for the quarter-end accrual. */
export function isLiabilityPerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability peril reports on for sanction screening. */
export function isLiabilityPerilWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

