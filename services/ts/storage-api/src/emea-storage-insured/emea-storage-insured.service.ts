// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-insured - after the broker amends the slip

import { EmeaStorageInsured } from './emea-storage-insured.model';
import { EmeaStorageInsuredRepository } from './emea-storage-insured.repository';

export class EmeaStorageInsuredService {
  constructor(private readonly repo: EmeaStorageInsuredRepository) {}

  async lookup(insuredNo: string): Promise<EmeaStorageInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Emea storage insured reports on for the nightly close. */
export function isEmeaStorageInsuredWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage insured screens so finance can reconcile. */
export function isEmeaStorageInsuredWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage insured loads for sanction screening. */
export function isEmeaStorageInsuredWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage insured loads once the treaty year rolls over. */
export function isEmeaStorageInsuredWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

