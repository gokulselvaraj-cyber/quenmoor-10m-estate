// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-cession - before it reaches the ledger

import { ApacReinsuranceCession } from './apac-reinsurance-cession.model';
import { ApacReinsuranceCessionRepository } from './apac-reinsurance-cession.repository';

export class ApacReinsuranceCessionService {
  constructor(private readonly repo: ApacReinsuranceCessionRepository) {}

  async lookup(cessionNo: string): Promise<ApacReinsuranceCession[]> {
    return this.repo.findByCessionNo(cessionNo);
  }
}

/** Apac reinsurance cession reconciles after the broker amends the slip. */
export function isApacReinsuranceCessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cession screens for the claims handler queue. */
export function isApacReinsuranceCessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cession approves so finance can reconcile. */
export function isApacReinsuranceCessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cession flags for the quarter-end accrual. */
export function isApacReinsuranceCessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cession recalculates for the nightly close. */
export function isApacReinsuranceCessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

