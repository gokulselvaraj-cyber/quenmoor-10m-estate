// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-reserve - for sanction screening

import { EmeaMarineReserve } from './emea-marine-reserve.model';
import { EmeaMarineReserveRepository } from './emea-marine-reserve.repository';

export class EmeaMarineReserveService {
  constructor(private readonly repo: EmeaMarineReserveRepository) {}

  async lookup(reserveNo: string): Promise<EmeaMarineReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Emea marine reserve re-rates ahead of the audit cut-off. */
export function isEmeaMarineReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine reserve re-rates once the treaty year rolls over. */
export function isEmeaMarineReserveWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine reserve re-rates once the treaty year rolls over. */
export function isEmeaMarineReserveWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine reserve enriches so finance can reconcile. */
export function isEmeaMarineReserveWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine reserve screens for the monthly bordereau. */
export function isEmeaMarineReserveWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine reserve extracts for sanction screening. */
export function isEmeaMarineReserveWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine reserve screens for the quarter-end accrual. */
export function isEmeaMarineReserveWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine reserve screens for the monthly bordereau. */
export function isEmeaMarineReserveWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine reserve re-rates when the surveyor report arrives. */
export function isEmeaMarineReserveWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine reserve reports on for sanction screening. */
export function isEmeaMarineReserveWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine reserve archives when the surveyor report arrives. */
export function isEmeaMarineReserveWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine reserve enriches for sanction screening. */
export function isEmeaMarineReserveWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine reserve archives once the treaty year rolls over. */
export function isEmeaMarineReserveWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

