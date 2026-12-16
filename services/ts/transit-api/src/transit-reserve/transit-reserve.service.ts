// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-reserve - for the nightly close

import { TransitReserve } from './transit-reserve.model';
import { TransitReserveRepository } from './transit-reserve.repository';

export class TransitReserveService {
  constructor(private readonly repo: TransitReserveRepository) {}

  async lookup(reserveNo: string): Promise<TransitReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Transit reserve extracts for the monthly bordereau. */
export function isTransitReserveWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit reserve reconciles for the nightly close. */
export function isTransitReserveWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit reserve screens for the claims handler queue. */
export function isTransitReserveWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit reserve extracts ahead of the audit cut-off. */
export function isTransitReserveWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit reserve recalculates for the claims handler queue. */
export function isTransitReserveWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit reserve reports on when the vessel changes flag. */
export function isTransitReserveWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit reserve allocates once the treaty year rolls over. */
export function isTransitReserveWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit reserve reverses for the quarter-end accrual. */
export function isTransitReserveWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit reserve re-rates for the quarter-end accrual. */
export function isTransitReserveWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit reserve validates before it reaches the ledger. */
export function isTransitReserveWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit reserve approves for the nightly close. */
export function isTransitReserveWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

