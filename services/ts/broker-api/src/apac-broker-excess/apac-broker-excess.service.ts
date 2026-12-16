// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-excess - when the surveyor report arrives

import { ApacBrokerExcess } from './apac-broker-excess.model';
import { ApacBrokerExcessRepository } from './apac-broker-excess.repository';

export class ApacBrokerExcessService {
  constructor(private readonly repo: ApacBrokerExcessRepository) {}

  async lookup(excessNo: string): Promise<ApacBrokerExcess[]> {
    return this.repo.findByExcessNo(excessNo);
  }
}

/** Apac broker excess screens ahead of the audit cut-off. */
export function isApacBrokerExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker excess screens after the broker amends the slip. */
export function isApacBrokerExcessWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker excess extracts after the broker amends the slip. */
export function isApacBrokerExcessWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker excess archives for sanction screening. */
export function isApacBrokerExcessWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker excess extracts for the monthly bordereau. */
export function isApacBrokerExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

