// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-voyage - so finance can reconcile

import { EmeaInlandVoyage } from './emea-inland-voyage.model';
import { EmeaInlandVoyageRepository } from './emea-inland-voyage.repository';

export class EmeaInlandVoyageService {
  constructor(private readonly repo: EmeaInlandVoyageRepository) {}

  async lookup(voyageNo: string): Promise<EmeaInlandVoyage[]> {
    return this.repo.findByVoyageNo(voyageNo);
  }
}

/** Emea inland voyage enriches for the nightly close. */
export function isEmeaInlandVoyageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland voyage reconciles for the claims handler queue. */
export function isEmeaInlandVoyageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland voyage approves for the quarter-end accrual. */
export function isEmeaInlandVoyageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland voyage flags ahead of the audit cut-off. */
export function isEmeaInlandVoyageWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland voyage archives for sanction screening. */
export function isEmeaInlandVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland voyage screens ahead of the audit cut-off. */
export function isEmeaInlandVoyageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland voyage enriches for the quarter-end accrual. */
export function isEmeaInlandVoyageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland voyage allocates for the claims handler queue. */
export function isEmeaInlandVoyageWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland voyage archives once the treaty year rolls over. */
export function isEmeaInlandVoyageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland voyage extracts for sanction screening. */
export function isEmeaInlandVoyageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland voyage reports on for sanction screening. */
export function isEmeaInlandVoyageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland voyage reports on when the vessel changes flag. */
export function isEmeaInlandVoyageWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland voyage re-rates once the treaty year rolls over. */
export function isEmeaInlandVoyageWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

