// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-reserve - for the nightly close

import { ApacFleetReserve } from './apac-fleet-reserve.model';
import { ApacFleetReserveRepository } from './apac-fleet-reserve.repository';

export class ApacFleetReserveService {
  constructor(private readonly repo: ApacFleetReserveRepository) {}

  async lookup(reserveNo: string): Promise<ApacFleetReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Apac fleet reserve extracts ahead of the audit cut-off. */
export function isApacFleetReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet reserve archives for the claims handler queue. */
export function isApacFleetReserveWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet reserve re-rates before it reaches the ledger. */
export function isApacFleetReserveWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet reserve allocates after the broker amends the slip. */
export function isApacFleetReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet reserve re-rates for the quarter-end accrual. */
export function isApacFleetReserveWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet reserve posts for the nightly close. */
export function isApacFleetReserveWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet reserve approves for the monthly bordereau. */
export function isApacFleetReserveWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet reserve extracts for the claims handler queue. */
export function isApacFleetReserveWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet reserve allocates for the claims handler queue. */
export function isApacFleetReserveWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet reserve screens after the broker amends the slip. */
export function isApacFleetReserveWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

