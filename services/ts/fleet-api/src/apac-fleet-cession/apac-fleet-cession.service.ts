// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-cession - for sanction screening

import { ApacFleetCession } from './apac-fleet-cession.model';
import { ApacFleetCessionRepository } from './apac-fleet-cession.repository';

export class ApacFleetCessionService {
  constructor(private readonly repo: ApacFleetCessionRepository) {}

  async lookup(cessionNo: string): Promise<ApacFleetCession[]> {
    return this.repo.findByCessionNo(cessionNo);
  }
}

/** Apac fleet cession posts before it reaches the ledger. */
export function isApacFleetCessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet cession enriches for the claims handler queue. */
export function isApacFleetCessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet cession posts for the quarter-end accrual. */
export function isApacFleetCessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet cession reverses before it reaches the ledger. */
export function isApacFleetCessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet cession approves when the vessel changes flag. */
export function isApacFleetCessionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

