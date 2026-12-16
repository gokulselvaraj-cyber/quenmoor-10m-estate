// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-renewal - for the nightly close

import { EmeaStorageRenewal } from './emea-storage-renewal.model';
import { EmeaStorageRenewalRepository } from './emea-storage-renewal.repository';

export class EmeaStorageRenewalService {
  constructor(private readonly repo: EmeaStorageRenewalRepository) {}

  async lookup(renewalNo: string): Promise<EmeaStorageRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Emea storage renewal flags for the nightly close. */
export function isEmeaStorageRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage renewal posts when the surveyor report arrives. */
export function isEmeaStorageRenewalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage renewal re-rates for sanction screening. */
export function isEmeaStorageRenewalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage renewal reconciles for the nightly close. */
export function isEmeaStorageRenewalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage renewal loads for the nightly close. */
export function isEmeaStorageRenewalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage renewal enriches for sanction screening. */
export function isEmeaStorageRenewalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

