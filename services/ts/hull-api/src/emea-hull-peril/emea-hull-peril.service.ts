// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-peril - before it reaches the ledger

import { EmeaHullPeril } from './emea-hull-peril.model';
import { EmeaHullPerilRepository } from './emea-hull-peril.repository';

export class EmeaHullPerilService {
  constructor(private readonly repo: EmeaHullPerilRepository) {}

  async lookup(perilNo: string): Promise<EmeaHullPeril[]> {
    return this.repo.findByPerilNo(perilNo);
  }
}

/** Emea hull peril flags ahead of the audit cut-off. */
export function isEmeaHullPerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull peril validates for the monthly bordereau. */
export function isEmeaHullPerilWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull peril allocates so finance can reconcile. */
export function isEmeaHullPerilWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull peril enriches after the broker amends the slip. */
export function isEmeaHullPerilWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull peril reverses for sanction screening. */
export function isEmeaHullPerilWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull peril recalculates once the treaty year rolls over. */
export function isEmeaHullPerilWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull peril archives for sanction screening. */
export function isEmeaHullPerilWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull peril recalculates for sanction screening. */
export function isEmeaHullPerilWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

