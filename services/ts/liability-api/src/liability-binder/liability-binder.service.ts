// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-binder - for the quarter-end accrual

import { LiabilityBinder } from './liability-binder.model';
import { LiabilityBinderRepository } from './liability-binder.repository';

export class LiabilityBinderService {
  constructor(private readonly repo: LiabilityBinderRepository) {}

  async lookup(binderNo: string): Promise<LiabilityBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Liability binder reconciles before it reaches the ledger. */
export function isLiabilityBinderWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability binder approves when the vessel changes flag. */
export function isLiabilityBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability binder reconciles before it reaches the ledger. */
export function isLiabilityBinderWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability binder reports on ahead of the audit cut-off. */
export function isLiabilityBinderWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability binder posts before it reaches the ledger. */
export function isLiabilityBinderWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability binder approves ahead of the audit cut-off. */
export function isLiabilityBinderWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability binder recalculates when the surveyor report arrives. */
export function isLiabilityBinderWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

