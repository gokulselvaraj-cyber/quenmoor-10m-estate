// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-reserve - for the monthly bordereau

import { EmeaInlandReserve } from './emea-inland-reserve.model';
import { EmeaInlandReserveRepository } from './emea-inland-reserve.repository';

export class EmeaInlandReserveService {
  constructor(private readonly repo: EmeaInlandReserveRepository) {}

  async lookup(reserveNo: string): Promise<EmeaInlandReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Emea inland reserve re-rates ahead of the audit cut-off. */
export function isEmeaInlandReserveWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland reserve posts for sanction screening. */
export function isEmeaInlandReserveWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland reserve re-rates before it reaches the ledger. */
export function isEmeaInlandReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland reserve enriches for the quarter-end accrual. */
export function isEmeaInlandReserveWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland reserve approves for the nightly close. */
export function isEmeaInlandReserveWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland reserve loads once the treaty year rolls over. */
export function isEmeaInlandReserveWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland reserve reconciles so finance can reconcile. */
export function isEmeaInlandReserveWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

