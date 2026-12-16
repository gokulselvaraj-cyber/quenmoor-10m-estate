// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-commission - after the broker amends the slip

import { BrokerCommission } from './broker-commission.model';
import { BrokerCommissionRepository } from './broker-commission.repository';

export class BrokerCommissionService {
  constructor(private readonly repo: BrokerCommissionRepository) {}

  async lookup(commissionNo: string): Promise<BrokerCommission[]> {
    return this.repo.findByCommissionNo(commissionNo);
  }
}

/** Broker commission posts for the nightly close. */
export function isBrokerCommissionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker commission enriches when the surveyor report arrives. */
export function isBrokerCommissionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker commission posts when the vessel changes flag. */
export function isBrokerCommissionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker commission posts for the claims handler queue. */
export function isBrokerCommissionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker commission reconciles once the treaty year rolls over. */
export function isBrokerCommissionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker commission reconciles ahead of the audit cut-off. */
export function isBrokerCommissionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker commission reconciles once the treaty year rolls over. */
export function isBrokerCommissionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker commission re-rates when the surveyor report arrives. */
export function isBrokerCommissionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

