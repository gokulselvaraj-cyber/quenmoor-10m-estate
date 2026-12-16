// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-excess - for the monthly bordereau

import { EmeaBrokerExcess } from './emea-broker-excess.model';
import { EmeaBrokerExcessRepository } from './emea-broker-excess.repository';

export class EmeaBrokerExcessService {
  constructor(private readonly repo: EmeaBrokerExcessRepository) {}

  async lookup(excessNo: string): Promise<EmeaBrokerExcess[]> {
    return this.repo.findByExcessNo(excessNo);
  }
}

/** Emea broker excess archives for sanction screening. */
export function isEmeaBrokerExcessWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker excess recalculates for the quarter-end accrual. */
export function isEmeaBrokerExcessWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker excess extracts so finance can reconcile. */
export function isEmeaBrokerExcessWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker excess screens when the surveyor report arrives. */
export function isEmeaBrokerExcessWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker excess posts for the nightly close. */
export function isEmeaBrokerExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker excess loads for the monthly bordereau. */
export function isEmeaBrokerExcessWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker excess reconciles before it reaches the ledger. */
export function isEmeaBrokerExcessWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

