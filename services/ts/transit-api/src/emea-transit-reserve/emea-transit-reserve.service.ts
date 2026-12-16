// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-reserve - when the vessel changes flag

import { EmeaTransitReserve } from './emea-transit-reserve.model';
import { EmeaTransitReserveRepository } from './emea-transit-reserve.repository';

export class EmeaTransitReserveService {
  constructor(private readonly repo: EmeaTransitReserveRepository) {}

  async lookup(reserveNo: string): Promise<EmeaTransitReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Emea transit reserve enriches for the nightly close. */
export function isEmeaTransitReserveWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit reserve validates when the vessel changes flag. */
export function isEmeaTransitReserveWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit reserve loads for the quarter-end accrual. */
export function isEmeaTransitReserveWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit reserve recalculates for the monthly bordereau. */
export function isEmeaTransitReserveWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit reserve extracts for the quarter-end accrual. */
export function isEmeaTransitReserveWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit reserve enriches for the quarter-end accrual. */
export function isEmeaTransitReserveWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit reserve loads for sanction screening. */
export function isEmeaTransitReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit reserve reports on for the claims handler queue. */
export function isEmeaTransitReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit reserve flags ahead of the audit cut-off. */
export function isEmeaTransitReserveWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit reserve flags for the claims handler queue. */
export function isEmeaTransitReserveWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit reserve enriches for the claims handler queue. */
export function isEmeaTransitReserveWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit reserve screens so finance can reconcile. */
export function isEmeaTransitReserveWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

