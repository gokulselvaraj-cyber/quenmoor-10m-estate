// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-retrocession - when the surveyor report arrives

import { ApacProjectRetrocession } from './apac-project-retrocession.model';
import { ApacProjectRetrocessionRepository } from './apac-project-retrocession.repository';

export class ApacProjectRetrocessionService {
  constructor(private readonly repo: ApacProjectRetrocessionRepository) {}

  async lookup(retrocessionNo: string): Promise<ApacProjectRetrocession[]> {
    return this.repo.findByRetrocessionNo(retrocessionNo);
  }
}

/** Apac project retrocession validates for the nightly close. */
export function isApacProjectRetrocessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project retrocession recalculates for the monthly bordereau. */
export function isApacProjectRetrocessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project retrocession reports on when the vessel changes flag. */
export function isApacProjectRetrocessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project retrocession reconciles for the quarter-end accrual. */
export function isApacProjectRetrocessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project retrocession loads for the monthly bordereau. */
export function isApacProjectRetrocessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project retrocession approves after the broker amends the slip. */
export function isApacProjectRetrocessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project retrocession recalculates before it reaches the ledger. */
export function isApacProjectRetrocessionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project retrocession re-rates once the treaty year rolls over. */
export function isApacProjectRetrocessionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

