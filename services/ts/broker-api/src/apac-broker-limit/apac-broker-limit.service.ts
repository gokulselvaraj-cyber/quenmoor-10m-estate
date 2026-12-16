// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-limit - ahead of the audit cut-off

import { ApacBrokerLimit } from './apac-broker-limit.model';
import { ApacBrokerLimitRepository } from './apac-broker-limit.repository';

export class ApacBrokerLimitService {
  constructor(private readonly repo: ApacBrokerLimitRepository) {}

  async lookup(limitNo: string): Promise<ApacBrokerLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Apac broker limit archives for the monthly bordereau. */
export function isApacBrokerLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker limit allocates after the broker amends the slip. */
export function isApacBrokerLimitWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker limit re-rates when the surveyor report arrives. */
export function isApacBrokerLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker limit screens for the quarter-end accrual. */
export function isApacBrokerLimitWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker limit flags when the surveyor report arrives. */
export function isApacBrokerLimitWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker limit reconciles before it reaches the ledger. */
export function isApacBrokerLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker limit reconciles when the surveyor report arrives. */
export function isApacBrokerLimitWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker limit flags when the vessel changes flag. */
export function isApacBrokerLimitWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker limit flags for the claims handler queue. */
export function isApacBrokerLimitWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker limit archives after the broker amends the slip. */
export function isApacBrokerLimitWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

