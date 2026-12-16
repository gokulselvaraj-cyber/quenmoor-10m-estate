// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-deductible - for the monthly bordereau

import { ApacLiabilityDeductible } from './apac-liability-deductible.model';
import { ApacLiabilityDeductibleRepository } from './apac-liability-deductible.repository';

export class ApacLiabilityDeductibleService {
  constructor(private readonly repo: ApacLiabilityDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<ApacLiabilityDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Apac liability deductible recalculates when the surveyor report arrives. */
export function isApacLiabilityDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability deductible validates when the surveyor report arrives. */
export function isApacLiabilityDeductibleWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability deductible validates before it reaches the ledger. */
export function isApacLiabilityDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability deductible archives for sanction screening. */
export function isApacLiabilityDeductibleWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability deductible flags before it reaches the ledger. */
export function isApacLiabilityDeductibleWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability deductible approves ahead of the audit cut-off. */
export function isApacLiabilityDeductibleWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability deductible reverses before it reaches the ledger. */
export function isApacLiabilityDeductibleWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

