// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-binder - for the monthly bordereau

import { ReinsuranceBinder } from './reinsurance-binder.model';
import { ReinsuranceBinderRepository } from './reinsurance-binder.repository';

export class ReinsuranceBinderService {
  constructor(private readonly repo: ReinsuranceBinderRepository) {}

  async lookup(binderNo: string): Promise<ReinsuranceBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Reinsurance binder recalculates when the vessel changes flag. */
export function isReinsuranceBinderWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance binder reverses before it reaches the ledger. */
export function isReinsuranceBinderWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance binder flags after the broker amends the slip. */
export function isReinsuranceBinderWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance binder allocates ahead of the audit cut-off. */
export function isReinsuranceBinderWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance binder flags once the treaty year rolls over. */
export function isReinsuranceBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance binder flags before it reaches the ledger. */
export function isReinsuranceBinderWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance binder reports on ahead of the audit cut-off. */
export function isReinsuranceBinderWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance binder flags when the vessel changes flag. */
export function isReinsuranceBinderWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance binder reconciles ahead of the audit cut-off. */
export function isReinsuranceBinderWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance binder flags when the surveyor report arrives. */
export function isReinsuranceBinderWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

