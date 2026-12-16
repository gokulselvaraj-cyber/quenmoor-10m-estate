// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-reserve - ahead of the audit cut-off

import { HullReserve } from './hull-reserve.model';
import { HullReserveRepository } from './hull-reserve.repository';

export class HullReserveService {
  constructor(private readonly repo: HullReserveRepository) {}

  async lookup(reserveNo: string): Promise<HullReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Hull reserve screens for the nightly close. */
export function isHullReserveWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull reserve allocates for sanction screening. */
export function isHullReserveWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull reserve recalculates for the claims handler queue. */
export function isHullReserveWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull reserve loads for the nightly close. */
export function isHullReserveWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull reserve posts ahead of the audit cut-off. */
export function isHullReserveWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull reserve recalculates once the treaty year rolls over. */
export function isHullReserveWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull reserve posts for the quarter-end accrual. */
export function isHullReserveWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull reserve loads before it reaches the ledger. */
export function isHullReserveWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull reserve validates so finance can reconcile. */
export function isHullReserveWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull reserve allocates once the treaty year rolls over. */
export function isHullReserveWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

