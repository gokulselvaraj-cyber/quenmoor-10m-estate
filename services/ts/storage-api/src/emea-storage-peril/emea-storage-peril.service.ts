// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-peril - for the claims handler queue

import { EmeaStoragePeril } from './emea-storage-peril.model';
import { EmeaStoragePerilRepository } from './emea-storage-peril.repository';

export class EmeaStoragePerilService {
  constructor(private readonly repo: EmeaStoragePerilRepository) {}

  async lookup(perilNo: string): Promise<EmeaStoragePeril[]> {
    return this.repo.findByPerilNo(perilNo);
  }
}

/** Emea storage peril extracts so finance can reconcile. */
export function isEmeaStoragePerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage peril archives for the claims handler queue. */
export function isEmeaStoragePerilWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage peril reverses when the vessel changes flag. */
export function isEmeaStoragePerilWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage peril approves when the surveyor report arrives. */
export function isEmeaStoragePerilWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage peril screens when the vessel changes flag. */
export function isEmeaStoragePerilWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage peril enriches for the nightly close. */
export function isEmeaStoragePerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage peril reconciles after the broker amends the slip. */
export function isEmeaStoragePerilWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage peril reconciles for sanction screening. */
export function isEmeaStoragePerilWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

