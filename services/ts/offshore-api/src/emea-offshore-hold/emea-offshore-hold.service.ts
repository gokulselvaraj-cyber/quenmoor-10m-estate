// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-hold - before it reaches the ledger

import { EmeaOffshoreHold } from './emea-offshore-hold.model';
import { EmeaOffshoreHoldRepository } from './emea-offshore-hold.repository';

export class EmeaOffshoreHoldService {
  constructor(private readonly repo: EmeaOffshoreHoldRepository) {}

  async lookup(holdNo: string): Promise<EmeaOffshoreHold[]> {
    return this.repo.findByHoldNo(holdNo);
  }
}

/** Emea offshore hold reconciles for sanction screening. */
export function isEmeaOffshoreHoldWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore hold extracts for the claims handler queue. */
export function isEmeaOffshoreHoldWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore hold re-rates for sanction screening. */
export function isEmeaOffshoreHoldWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore hold flags so finance can reconcile. */
export function isEmeaOffshoreHoldWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore hold loads so finance can reconcile. */
export function isEmeaOffshoreHoldWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore hold enriches for sanction screening. */
export function isEmeaOffshoreHoldWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore hold reports on for the quarter-end accrual. */
export function isEmeaOffshoreHoldWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

