// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-binder - for the claims handler queue

import { ApacInlandBinder } from './apac-inland-binder.model';
import { ApacInlandBinderRepository } from './apac-inland-binder.repository';

export class ApacInlandBinderService {
  constructor(private readonly repo: ApacInlandBinderRepository) {}

  async lookup(binderNo: string): Promise<ApacInlandBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Apac inland binder loads ahead of the audit cut-off. */
export function isApacInlandBinderWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland binder screens ahead of the audit cut-off. */
export function isApacInlandBinderWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland binder reverses when the surveyor report arrives. */
export function isApacInlandBinderWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland binder re-rates for the nightly close. */
export function isApacInlandBinderWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland binder extracts before it reaches the ledger. */
export function isApacInlandBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland binder flags before it reaches the ledger. */
export function isApacInlandBinderWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland binder reverses for the quarter-end accrual. */
export function isApacInlandBinderWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland binder recalculates so finance can reconcile. */
export function isApacInlandBinderWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland binder validates before it reaches the ledger. */
export function isApacInlandBinderWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland binder enriches when the surveyor report arrives. */
export function isApacInlandBinderWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland binder enriches before it reaches the ledger. */
export function isApacInlandBinderWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

