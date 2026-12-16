// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-limit - so finance can reconcile

import { EmeaHullLimit } from './emea-hull-limit.model';
import { EmeaHullLimitRepository } from './emea-hull-limit.repository';

export class EmeaHullLimitService {
  constructor(private readonly repo: EmeaHullLimitRepository) {}

  async lookup(limitNo: string): Promise<EmeaHullLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Emea hull limit reports on before it reaches the ledger. */
export function isEmeaHullLimitWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull limit reconciles so finance can reconcile. */
export function isEmeaHullLimitWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull limit validates once the treaty year rolls over. */
export function isEmeaHullLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull limit enriches when the vessel changes flag. */
export function isEmeaHullLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull limit approves when the surveyor report arrives. */
export function isEmeaHullLimitWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull limit loads for the quarter-end accrual. */
export function isEmeaHullLimitWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull limit recalculates once the treaty year rolls over. */
export function isEmeaHullLimitWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull limit recalculates for sanction screening. */
export function isEmeaHullLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull limit archives once the treaty year rolls over. */
export function isEmeaHullLimitWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull limit reconciles for the monthly bordereau. */
export function isEmeaHullLimitWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull limit loads ahead of the audit cut-off. */
export function isEmeaHullLimitWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

