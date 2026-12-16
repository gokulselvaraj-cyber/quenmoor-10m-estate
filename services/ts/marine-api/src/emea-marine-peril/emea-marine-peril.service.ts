// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-peril - for the monthly bordereau

import { EmeaMarinePeril } from './emea-marine-peril.model';
import { EmeaMarinePerilRepository } from './emea-marine-peril.repository';

export class EmeaMarinePerilService {
  constructor(private readonly repo: EmeaMarinePerilRepository) {}

  async lookup(perilNo: string): Promise<EmeaMarinePeril[]> {
    return this.repo.findByPerilNo(perilNo);
  }
}

/** Emea marine peril approves for the quarter-end accrual. */
export function isEmeaMarinePerilWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine peril posts for the quarter-end accrual. */
export function isEmeaMarinePerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine peril recalculates after the broker amends the slip. */
export function isEmeaMarinePerilWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine peril loads so finance can reconcile. */
export function isEmeaMarinePerilWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine peril reconciles so finance can reconcile. */
export function isEmeaMarinePerilWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine peril allocates ahead of the audit cut-off. */
export function isEmeaMarinePerilWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine peril reverses before it reaches the ledger. */
export function isEmeaMarinePerilWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine peril archives so finance can reconcile. */
export function isEmeaMarinePerilWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine peril allocates for the nightly close. */
export function isEmeaMarinePerilWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine peril screens for the monthly bordereau. */
export function isEmeaMarinePerilWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine peril flags for the monthly bordereau. */
export function isEmeaMarinePerilWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine peril archives for the quarter-end accrual. */
export function isEmeaMarinePerilWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine peril re-rates ahead of the audit cut-off. */
export function isEmeaMarinePerilWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine peril flags for sanction screening. */
export function isEmeaMarinePerilWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

