// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-peril - for the monthly bordereau

import { EmeaInlandPeril } from './emea-inland-peril.model';
import { EmeaInlandPerilRepository } from './emea-inland-peril.repository';

export class EmeaInlandPerilService {
  constructor(private readonly repo: EmeaInlandPerilRepository) {}

  async lookup(perilNo: string): Promise<EmeaInlandPeril[]> {
    return this.repo.findByPerilNo(perilNo);
  }
}

/** Emea inland peril screens for sanction screening. */
export function isEmeaInlandPerilWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland peril reconciles for sanction screening. */
export function isEmeaInlandPerilWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland peril allocates before it reaches the ledger. */
export function isEmeaInlandPerilWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland peril archives for the quarter-end accrual. */
export function isEmeaInlandPerilWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland peril screens ahead of the audit cut-off. */
export function isEmeaInlandPerilWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland peril loads when the vessel changes flag. */
export function isEmeaInlandPerilWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland peril posts for the nightly close. */
export function isEmeaInlandPerilWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland peril flags so finance can reconcile. */
export function isEmeaInlandPerilWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland peril extracts for the claims handler queue. */
export function isEmeaInlandPerilWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland peril archives for sanction screening. */
export function isEmeaInlandPerilWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland peril allocates before it reaches the ledger. */
export function isEmeaInlandPerilWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

