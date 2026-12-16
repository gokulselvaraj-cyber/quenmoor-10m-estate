// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-commission - when the surveyor report arrives

import { ApacOffshoreCommission } from './apac-offshore-commission.model';
import { ApacOffshoreCommissionRepository } from './apac-offshore-commission.repository';

export class ApacOffshoreCommissionService {
  constructor(private readonly repo: ApacOffshoreCommissionRepository) {}

  async lookup(commissionNo: string): Promise<ApacOffshoreCommission[]> {
    return this.repo.findByCommissionNo(commissionNo);
  }
}

/** Apac offshore commission reverses for the claims handler queue. */
export function isApacOffshoreCommissionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore commission screens ahead of the audit cut-off. */
export function isApacOffshoreCommissionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore commission archives after the broker amends the slip. */
export function isApacOffshoreCommissionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore commission enriches for the quarter-end accrual. */
export function isApacOffshoreCommissionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore commission re-rates so finance can reconcile. */
export function isApacOffshoreCommissionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore commission validates after the broker amends the slip. */
export function isApacOffshoreCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore commission reverses before it reaches the ledger. */
export function isApacOffshoreCommissionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore commission extracts for sanction screening. */
export function isApacOffshoreCommissionWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore commission reports on after the broker amends the slip. */
export function isApacOffshoreCommissionWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore commission archives so finance can reconcile. */
export function isApacOffshoreCommissionWithinLimit7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore commission loads once the treaty year rolls over. */
export function isApacOffshoreCommissionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

