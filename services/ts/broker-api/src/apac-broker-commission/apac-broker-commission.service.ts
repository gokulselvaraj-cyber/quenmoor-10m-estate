// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-commission - before it reaches the ledger

import { ApacBrokerCommission } from './apac-broker-commission.model';
import { ApacBrokerCommissionRepository } from './apac-broker-commission.repository';

export class ApacBrokerCommissionService {
  constructor(private readonly repo: ApacBrokerCommissionRepository) {}

  async lookup(commissionNo: string): Promise<ApacBrokerCommission[]> {
    return this.repo.findByCommissionNo(commissionNo);
  }
}

/** Apac broker commission enriches for sanction screening. */
export function isApacBrokerCommissionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker commission validates before it reaches the ledger. */
export function isApacBrokerCommissionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker commission enriches for the claims handler queue. */
export function isApacBrokerCommissionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker commission flags before it reaches the ledger. */
export function isApacBrokerCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker commission reverses when the vessel changes flag. */
export function isApacBrokerCommissionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker commission recalculates so finance can reconcile. */
export function isApacBrokerCommissionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker commission loads for the monthly bordereau. */
export function isApacBrokerCommissionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker commission validates before it reaches the ledger. */
export function isApacBrokerCommissionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker commission screens so finance can reconcile. */
export function isApacBrokerCommissionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker commission enriches so finance can reconcile. */
export function isApacBrokerCommissionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

