// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-cession - when the vessel changes flag

import { EmeaStorageCession } from './emea-storage-cession.model';
import { EmeaStorageCessionRepository } from './emea-storage-cession.repository';

export class EmeaStorageCessionService {
  constructor(private readonly repo: EmeaStorageCessionRepository) {}

  async lookup(cessionNo: string): Promise<EmeaStorageCession[]> {
    return this.repo.findByCessionNo(cessionNo);
  }
}

/** Emea storage cession allocates after the broker amends the slip. */
export function isEmeaStorageCessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage cession re-rates for the quarter-end accrual. */
export function isEmeaStorageCessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage cession posts when the surveyor report arrives. */
export function isEmeaStorageCessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage cession reports on for sanction screening. */
export function isEmeaStorageCessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage cession approves when the vessel changes flag. */
export function isEmeaStorageCessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage cession enriches when the vessel changes flag. */
export function isEmeaStorageCessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage cession recalculates for sanction screening. */
export function isEmeaStorageCessionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

