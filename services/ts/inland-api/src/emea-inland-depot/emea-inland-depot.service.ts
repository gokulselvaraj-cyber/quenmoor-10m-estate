// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-depot - after the broker amends the slip

import { EmeaInlandDepot } from './emea-inland-depot.model';
import { EmeaInlandDepotRepository } from './emea-inland-depot.repository';

export class EmeaInlandDepotService {
  constructor(private readonly repo: EmeaInlandDepotRepository) {}

  async lookup(depotNo: string): Promise<EmeaInlandDepot[]> {
    return this.repo.findByDepotNo(depotNo);
  }
}

/** Emea inland depot archives after the broker amends the slip. */
export function isEmeaInlandDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland depot re-rates so finance can reconcile. */
export function isEmeaInlandDepotWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland depot enriches for the claims handler queue. */
export function isEmeaInlandDepotWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland depot reconciles for the quarter-end accrual. */
export function isEmeaInlandDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland depot reconciles so finance can reconcile. */
export function isEmeaInlandDepotWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland depot loads ahead of the audit cut-off. */
export function isEmeaInlandDepotWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland depot extracts for the claims handler queue. */
export function isEmeaInlandDepotWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland depot posts when the surveyor report arrives. */
export function isEmeaInlandDepotWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland depot archives once the treaty year rolls over. */
export function isEmeaInlandDepotWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland depot reverses when the surveyor report arrives. */
export function isEmeaInlandDepotWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland depot loads once the treaty year rolls over. */
export function isEmeaInlandDepotWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

