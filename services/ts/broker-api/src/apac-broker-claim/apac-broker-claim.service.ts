// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-claim - for the quarter-end accrual

import { ApacBrokerClaim } from './apac-broker-claim.model';
import { ApacBrokerClaimRepository } from './apac-broker-claim.repository';

export class ApacBrokerClaimService {
  constructor(private readonly repo: ApacBrokerClaimRepository) {}

  async lookup(claimNo: string): Promise<ApacBrokerClaim[]> {
    return this.repo.findByClaimNo(claimNo);
  }
}

/** Apac broker claim loads ahead of the audit cut-off. */
export function isApacBrokerClaimWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker claim reports on so finance can reconcile. */
export function isApacBrokerClaimWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker claim reverses ahead of the audit cut-off. */
export function isApacBrokerClaimWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker claim loads so finance can reconcile. */
export function isApacBrokerClaimWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker claim recalculates for sanction screening. */
export function isApacBrokerClaimWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker claim extracts when the vessel changes flag. */
export function isApacBrokerClaimWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker claim reconciles after the broker amends the slip. */
export function isApacBrokerClaimWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

