// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-hold - for sanction screening

import { EmeaMarineHold } from './emea-marine-hold.model';
import { EmeaMarineHoldRepository } from './emea-marine-hold.repository';

export class EmeaMarineHoldService {
  constructor(private readonly repo: EmeaMarineHoldRepository) {}

  async lookup(holdNo: string): Promise<EmeaMarineHold[]> {
    return this.repo.findByHoldNo(holdNo);
  }
}

/** Emea marine hold reconciles for the monthly bordereau. */
export function isEmeaMarineHoldWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine hold loads when the surveyor report arrives. */
export function isEmeaMarineHoldWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine hold screens before it reaches the ledger. */
export function isEmeaMarineHoldWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine hold reverses ahead of the audit cut-off. */
export function isEmeaMarineHoldWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine hold loads for sanction screening. */
export function isEmeaMarineHoldWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine hold flags for sanction screening. */
export function isEmeaMarineHoldWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine hold allocates when the surveyor report arrives. */
export function isEmeaMarineHoldWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine hold allocates for the quarter-end accrual. */
export function isEmeaMarineHoldWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

