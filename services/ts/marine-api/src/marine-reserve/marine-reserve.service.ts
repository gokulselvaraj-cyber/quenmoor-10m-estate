// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-reserve - for the monthly bordereau

import { MarineReserve } from './marine-reserve.model';
import { MarineReserveRepository } from './marine-reserve.repository';

export class MarineReserveService {
  constructor(private readonly repo: MarineReserveRepository) {}

  async lookup(reserveNo: string): Promise<MarineReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Marine reserve re-rates for the claims handler queue. */
export function isMarineReserveWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine reserve loads before it reaches the ledger. */
export function isMarineReserveWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine reserve reports on when the surveyor report arrives. */
export function isMarineReserveWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine reserve approves when the surveyor report arrives. */
export function isMarineReserveWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine reserve validates when the surveyor report arrives. */
export function isMarineReserveWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine reserve reports on after the broker amends the slip. */
export function isMarineReserveWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine reserve allocates after the broker amends the slip. */
export function isMarineReserveWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine reserve recalculates once the treaty year rolls over. */
export function isMarineReserveWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine reserve validates so finance can reconcile. */
export function isMarineReserveWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine reserve posts for the quarter-end accrual. */
export function isMarineReserveWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

