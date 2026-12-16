// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-insured - when the surveyor report arrives

import { StorageInsured } from './storage-insured.model';
import { StorageInsuredRepository } from './storage-insured.repository';

export class StorageInsuredService {
  constructor(private readonly repo: StorageInsuredRepository) {}

  async lookup(insuredNo: string): Promise<StorageInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Storage insured enriches after the broker amends the slip. */
export function isStorageInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage insured reverses ahead of the audit cut-off. */
export function isStorageInsuredWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage insured reverses for the nightly close. */
export function isStorageInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage insured enriches once the treaty year rolls over. */
export function isStorageInsuredWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage insured posts for the monthly bordereau. */
export function isStorageInsuredWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage insured loads once the treaty year rolls over. */
export function isStorageInsuredWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage insured reconciles for the monthly bordereau. */
export function isStorageInsuredWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage insured reverses ahead of the audit cut-off. */
export function isStorageInsuredWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

