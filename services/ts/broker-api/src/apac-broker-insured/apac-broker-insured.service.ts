// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-insured - for the quarter-end accrual

import { ApacBrokerInsured } from './apac-broker-insured.model';
import { ApacBrokerInsuredRepository } from './apac-broker-insured.repository';

export class ApacBrokerInsuredService {
  constructor(private readonly repo: ApacBrokerInsuredRepository) {}

  async lookup(insuredNo: string): Promise<ApacBrokerInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Apac broker insured reports on when the surveyor report arrives. */
export function isApacBrokerInsuredWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker insured recalculates after the broker amends the slip. */
export function isApacBrokerInsuredWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker insured allocates so finance can reconcile. */
export function isApacBrokerInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker insured posts once the treaty year rolls over. */
export function isApacBrokerInsuredWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker insured extracts after the broker amends the slip. */
export function isApacBrokerInsuredWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker insured validates when the vessel changes flag. */
export function isApacBrokerInsuredWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker insured enriches when the vessel changes flag. */
export function isApacBrokerInsuredWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker insured loads for the nightly close. */
export function isApacBrokerInsuredWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker insured posts when the surveyor report arrives. */
export function isApacBrokerInsuredWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker insured reverses for the claims handler queue. */
export function isApacBrokerInsuredWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker insured extracts ahead of the audit cut-off. */
export function isApacBrokerInsuredWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

