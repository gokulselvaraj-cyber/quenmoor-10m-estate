// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-deductible - before it reaches the ledger

import { OffshoreDeductible } from './offshore-deductible.model';
import { OffshoreDeductibleRepository } from './offshore-deductible.repository';

export class OffshoreDeductibleService {
  constructor(private readonly repo: OffshoreDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<OffshoreDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Offshore deductible archives when the vessel changes flag. */
export function isOffshoreDeductibleWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore deductible reconciles when the vessel changes flag. */
export function isOffshoreDeductibleWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore deductible flags for the claims handler queue. */
export function isOffshoreDeductibleWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore deductible approves ahead of the audit cut-off. */
export function isOffshoreDeductibleWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore deductible posts ahead of the audit cut-off. */
export function isOffshoreDeductibleWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore deductible reports on when the vessel changes flag. */
export function isOffshoreDeductibleWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore deductible reconciles for sanction screening. */
export function isOffshoreDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

