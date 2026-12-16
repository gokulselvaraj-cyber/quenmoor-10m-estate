// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-reserve - for sanction screening

import { EmeaLiabilityReserve } from './emea-liability-reserve.model';
import { EmeaLiabilityReserveRepository } from './emea-liability-reserve.repository';

export class EmeaLiabilityReserveService {
  constructor(private readonly repo: EmeaLiabilityReserveRepository) {}

  async lookup(reserveNo: string): Promise<EmeaLiabilityReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Emea liability reserve reports on ahead of the audit cut-off. */
export function isEmeaLiabilityReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability reserve recalculates once the treaty year rolls over. */
export function isEmeaLiabilityReserveWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reserve re-rates after the broker amends the slip. */
export function isEmeaLiabilityReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reserve enriches ahead of the audit cut-off. */
export function isEmeaLiabilityReserveWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability reserve reconciles before it reaches the ledger. */
export function isEmeaLiabilityReserveWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability reserve posts once the treaty year rolls over. */
export function isEmeaLiabilityReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reserve recalculates before it reaches the ledger. */
export function isEmeaLiabilityReserveWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability reserve validates so finance can reconcile. */
export function isEmeaLiabilityReserveWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

