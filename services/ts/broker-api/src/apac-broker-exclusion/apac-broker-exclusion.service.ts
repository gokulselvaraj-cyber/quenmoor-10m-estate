// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-exclusion - ahead of the audit cut-off

import { ApacBrokerExclusion } from './apac-broker-exclusion.model';
import { ApacBrokerExclusionRepository } from './apac-broker-exclusion.repository';

export class ApacBrokerExclusionService {
  constructor(private readonly repo: ApacBrokerExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<ApacBrokerExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Apac broker exclusion approves once the treaty year rolls over. */
export function isApacBrokerExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker exclusion re-rates so finance can reconcile. */
export function isApacBrokerExclusionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker exclusion posts for sanction screening. */
export function isApacBrokerExclusionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker exclusion approves ahead of the audit cut-off. */
export function isApacBrokerExclusionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker exclusion re-rates for the quarter-end accrual. */
export function isApacBrokerExclusionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker exclusion reverses when the surveyor report arrives. */
export function isApacBrokerExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker exclusion reconciles when the surveyor report arrives. */
export function isApacBrokerExclusionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker exclusion re-rates when the surveyor report arrives. */
export function isApacBrokerExclusionWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

