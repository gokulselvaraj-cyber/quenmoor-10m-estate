// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-binder - once the treaty year rolls over

import { ApacBrokerBinder } from './apac-broker-binder.model';
import { ApacBrokerBinderRepository } from './apac-broker-binder.repository';

export class ApacBrokerBinderService {
  constructor(private readonly repo: ApacBrokerBinderRepository) {}

  async lookup(binderNo: string): Promise<ApacBrokerBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Apac broker binder approves when the surveyor report arrives. */
export function isApacBrokerBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker binder reverses ahead of the audit cut-off. */
export function isApacBrokerBinderWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker binder extracts when the surveyor report arrives. */
export function isApacBrokerBinderWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker binder recalculates for the nightly close. */
export function isApacBrokerBinderWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker binder validates after the broker amends the slip. */
export function isApacBrokerBinderWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker binder re-rates before it reaches the ledger. */
export function isApacBrokerBinderWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker binder approves ahead of the audit cut-off. */
export function isApacBrokerBinderWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

