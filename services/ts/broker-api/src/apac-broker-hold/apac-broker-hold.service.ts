// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-hold - so finance can reconcile

import { ApacBrokerHold } from './apac-broker-hold.model';
import { ApacBrokerHoldRepository } from './apac-broker-hold.repository';

export class ApacBrokerHoldService {
  constructor(private readonly repo: ApacBrokerHoldRepository) {}

  async lookup(holdNo: string): Promise<ApacBrokerHold[]> {
    return this.repo.findByHoldNo(holdNo);
  }
}

/** Apac broker hold posts after the broker amends the slip. */
export function isApacBrokerHoldWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker hold reverses when the vessel changes flag. */
export function isApacBrokerHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker hold reconciles for the nightly close. */
export function isApacBrokerHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker hold archives for sanction screening. */
export function isApacBrokerHoldWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker hold allocates for sanction screening. */
export function isApacBrokerHoldWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

