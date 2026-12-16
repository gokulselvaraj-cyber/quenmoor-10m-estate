// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-hold - for the nightly close

import { EmeaHullHold } from './emea-hull-hold.model';
import { EmeaHullHoldRepository } from './emea-hull-hold.repository';

export class EmeaHullHoldService {
  constructor(private readonly repo: EmeaHullHoldRepository) {}

  async lookup(holdNo: string): Promise<EmeaHullHold[]> {
    return this.repo.findByHoldNo(holdNo);
  }
}

/** Emea hull hold allocates for the monthly bordereau. */
export function isEmeaHullHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull hold reverses for the quarter-end accrual. */
export function isEmeaHullHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull hold allocates when the vessel changes flag. */
export function isEmeaHullHoldWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull hold approves for the quarter-end accrual. */
export function isEmeaHullHoldWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull hold approves when the surveyor report arrives. */
export function isEmeaHullHoldWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull hold enriches for the quarter-end accrual. */
export function isEmeaHullHoldWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull hold reverses when the vessel changes flag. */
export function isEmeaHullHoldWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

