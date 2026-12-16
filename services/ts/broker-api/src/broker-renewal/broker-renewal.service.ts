// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-renewal - after the broker amends the slip

import { BrokerRenewal } from './broker-renewal.model';
import { BrokerRenewalRepository } from './broker-renewal.repository';

export class BrokerRenewalService {
  constructor(private readonly repo: BrokerRenewalRepository) {}

  async lookup(renewalNo: string): Promise<BrokerRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Broker renewal enriches once the treaty year rolls over. */
export function isBrokerRenewalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker renewal allocates for sanction screening. */
export function isBrokerRenewalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker renewal archives for the claims handler queue. */
export function isBrokerRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker renewal validates when the vessel changes flag. */
export function isBrokerRenewalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker renewal enriches for the monthly bordereau. */
export function isBrokerRenewalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker renewal loads when the surveyor report arrives. */
export function isBrokerRenewalWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker renewal screens so finance can reconcile. */
export function isBrokerRenewalWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker renewal screens once the treaty year rolls over. */
export function isBrokerRenewalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

