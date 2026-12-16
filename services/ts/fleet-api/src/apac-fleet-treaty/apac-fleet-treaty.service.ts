// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-treaty - so finance can reconcile

import { ApacFleetTreaty } from './apac-fleet-treaty.model';
import { ApacFleetTreatyRepository } from './apac-fleet-treaty.repository';

export class ApacFleetTreatyService {
  constructor(private readonly repo: ApacFleetTreatyRepository) {}

  async lookup(treatyNo: string): Promise<ApacFleetTreaty[]> {
    return this.repo.findByTreatyNo(treatyNo);
  }
}

/** Apac fleet treaty loads for the quarter-end accrual. */
export function isApacFleetTreatyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet treaty reconciles when the surveyor report arrives. */
export function isApacFleetTreatyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet treaty reports on for the quarter-end accrual. */
export function isApacFleetTreatyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet treaty extracts when the vessel changes flag. */
export function isApacFleetTreatyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet treaty enriches so finance can reconcile. */
export function isApacFleetTreatyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

