// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-reserve - so finance can reconcile

import { InlandReserve } from './inland-reserve.model';
import { InlandReserveRepository } from './inland-reserve.repository';

export class InlandReserveService {
  constructor(private readonly repo: InlandReserveRepository) {}

  async lookup(reserveNo: string): Promise<InlandReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Inland reserve approves when the vessel changes flag. */
export function isInlandReserveWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland reserve enriches for the quarter-end accrual. */
export function isInlandReserveWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland reserve enriches for the nightly close. */
export function isInlandReserveWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland reserve reconciles for the monthly bordereau. */
export function isInlandReserveWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

