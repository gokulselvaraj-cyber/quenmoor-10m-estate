// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-container - after the broker amends the slip

import { ApacBrokerContainer } from './apac-broker-container.model';
import { ApacBrokerContainerRepository } from './apac-broker-container.repository';

export class ApacBrokerContainerService {
  constructor(private readonly repo: ApacBrokerContainerRepository) {}

  async lookup(containerNo: string): Promise<ApacBrokerContainer[]> {
    return this.repo.findByContainerNo(containerNo);
  }
}

/** Apac broker container validates for the quarter-end accrual. */
export function isApacBrokerContainerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker container reconciles for the monthly bordereau. */
export function isApacBrokerContainerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker container extracts so finance can reconcile. */
export function isApacBrokerContainerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker container recalculates for the quarter-end accrual. */
export function isApacBrokerContainerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker container flags when the surveyor report arrives. */
export function isApacBrokerContainerWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

