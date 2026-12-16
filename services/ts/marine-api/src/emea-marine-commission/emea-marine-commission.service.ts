// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-commission - for the nightly close

import { EmeaMarineCommission } from './emea-marine-commission.model';
import { EmeaMarineCommissionRepository } from './emea-marine-commission.repository';

export class EmeaMarineCommissionService {
  constructor(private readonly repo: EmeaMarineCommissionRepository) {}

  async lookup(commissionNo: string): Promise<EmeaMarineCommission[]> {
    return this.repo.findByCommissionNo(commissionNo);
  }
}

/** Emea marine commission reconciles when the surveyor report arrives. */
export function isEmeaMarineCommissionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine commission flags ahead of the audit cut-off. */
export function isEmeaMarineCommissionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine commission recalculates when the surveyor report arrives. */
export function isEmeaMarineCommissionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine commission posts after the broker amends the slip. */
export function isEmeaMarineCommissionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine commission validates when the surveyor report arrives. */
export function isEmeaMarineCommissionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine commission extracts so finance can reconcile. */
export function isEmeaMarineCommissionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine commission extracts before it reaches the ledger. */
export function isEmeaMarineCommissionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine commission reports on once the treaty year rolls over. */
export function isEmeaMarineCommissionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine commission loads so finance can reconcile. */
export function isEmeaMarineCommissionWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine commission approves when the surveyor report arrives. */
export function isEmeaMarineCommissionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine commission screens after the broker amends the slip. */
export function isEmeaMarineCommissionWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

