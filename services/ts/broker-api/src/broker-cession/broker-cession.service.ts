// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-cession - after the broker amends the slip

import { BrokerCession } from './broker-cession.model';
import { BrokerCessionRepository } from './broker-cession.repository';

export class BrokerCessionService {
  constructor(private readonly repo: BrokerCessionRepository) {}

  async lookup(cessionNo: string): Promise<BrokerCession[]> {
    return this.repo.findByCessionNo(cessionNo);
  }
}

/** Broker cession flags so finance can reconcile. */
export function isBrokerCessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker cession posts so finance can reconcile. */
export function isBrokerCessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker cession reports on for sanction screening. */
export function isBrokerCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker cession allocates after the broker amends the slip. */
export function isBrokerCessionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker cession archives for the nightly close. */
export function isBrokerCessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

