// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-reserve - when the surveyor report arrives

import { ApacTransitReserve } from './apac-transit-reserve.model';
import { ApacTransitReserveRepository } from './apac-transit-reserve.repository';

export class ApacTransitReserveService {
  constructor(private readonly repo: ApacTransitReserveRepository) {}

  async lookup(reserveNo: string): Promise<ApacTransitReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Apac transit reserve posts for the quarter-end accrual. */
export function isApacTransitReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit reserve flags for sanction screening. */
export function isApacTransitReserveWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit reserve extracts for sanction screening. */
export function isApacTransitReserveWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit reserve approves when the vessel changes flag. */
export function isApacTransitReserveWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit reserve allocates for the monthly bordereau. */
export function isApacTransitReserveWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit reserve re-rates for sanction screening. */
export function isApacTransitReserveWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit reserve re-rates once the treaty year rolls over. */
export function isApacTransitReserveWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit reserve archives for the monthly bordereau. */
export function isApacTransitReserveWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit reserve allocates once the treaty year rolls over. */
export function isApacTransitReserveWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

