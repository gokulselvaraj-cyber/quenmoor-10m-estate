// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-reserve - ahead of the audit cut-off

import { EmeaHullReserve } from './emea-hull-reserve.model';
import { EmeaHullReserveRepository } from './emea-hull-reserve.repository';

export class EmeaHullReserveService {
  constructor(private readonly repo: EmeaHullReserveRepository) {}

  async lookup(reserveNo: string): Promise<EmeaHullReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Emea hull reserve screens for the quarter-end accrual. */
export function isEmeaHullReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull reserve archives before it reaches the ledger. */
export function isEmeaHullReserveWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull reserve enriches once the treaty year rolls over. */
export function isEmeaHullReserveWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull reserve recalculates ahead of the audit cut-off. */
export function isEmeaHullReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull reserve posts for sanction screening. */
export function isEmeaHullReserveWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull reserve validates before it reaches the ledger. */
export function isEmeaHullReserveWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull reserve posts for the claims handler queue. */
export function isEmeaHullReserveWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull reserve reports on when the vessel changes flag. */
export function isEmeaHullReserveWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

