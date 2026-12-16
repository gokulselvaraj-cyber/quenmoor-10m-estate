// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-binder - for the nightly close

import { ApacReinsuranceBinder } from './apac-reinsurance-binder.model';
import { ApacReinsuranceBinderRepository } from './apac-reinsurance-binder.repository';

export class ApacReinsuranceBinderService {
  constructor(private readonly repo: ApacReinsuranceBinderRepository) {}

  async lookup(binderNo: string): Promise<ApacReinsuranceBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Apac reinsurance binder re-rates when the vessel changes flag. */
export function isApacReinsuranceBinderWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder enriches for the nightly close. */
export function isApacReinsuranceBinderWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder approves for the nightly close. */
export function isApacReinsuranceBinderWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder archives so finance can reconcile. */
export function isApacReinsuranceBinderWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder reconciles so finance can reconcile. */
export function isApacReinsuranceBinderWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder loads before it reaches the ledger. */
export function isApacReinsuranceBinderWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder posts once the treaty year rolls over. */
export function isApacReinsuranceBinderWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder screens so finance can reconcile. */
export function isApacReinsuranceBinderWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

