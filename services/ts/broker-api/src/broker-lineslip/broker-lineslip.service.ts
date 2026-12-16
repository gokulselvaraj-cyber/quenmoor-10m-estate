// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-lineslip - before it reaches the ledger

import { BrokerLineslip } from './broker-lineslip.model';
import { BrokerLineslipRepository } from './broker-lineslip.repository';

export class BrokerLineslipService {
  constructor(private readonly repo: BrokerLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<BrokerLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Broker lineslip allocates for the claims handler queue. */
export function isBrokerLineslipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker lineslip approves for the nightly close. */
export function isBrokerLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker lineslip reconciles so finance can reconcile. */
export function isBrokerLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker lineslip screens after the broker amends the slip. */
export function isBrokerLineslipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker lineslip allocates so finance can reconcile. */
export function isBrokerLineslipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker lineslip enriches when the surveyor report arrives. */
export function isBrokerLineslipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker lineslip recalculates ahead of the audit cut-off. */
export function isBrokerLineslipWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker lineslip posts when the vessel changes flag. */
export function isBrokerLineslipWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

