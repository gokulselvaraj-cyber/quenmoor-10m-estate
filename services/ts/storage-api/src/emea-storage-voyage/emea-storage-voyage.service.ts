// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-voyage - when the vessel changes flag

import { EmeaStorageVoyage } from './emea-storage-voyage.model';
import { EmeaStorageVoyageRepository } from './emea-storage-voyage.repository';

export class EmeaStorageVoyageService {
  constructor(private readonly repo: EmeaStorageVoyageRepository) {}

  async lookup(voyageNo: string): Promise<EmeaStorageVoyage[]> {
    return this.repo.findByVoyageNo(voyageNo);
  }
}

/** Emea storage voyage validates for the claims handler queue. */
export function isEmeaStorageVoyageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage voyage enriches for sanction screening. */
export function isEmeaStorageVoyageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage voyage re-rates so finance can reconcile. */
export function isEmeaStorageVoyageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage voyage flags for the claims handler queue. */
export function isEmeaStorageVoyageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage voyage loads when the vessel changes flag. */
export function isEmeaStorageVoyageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage voyage reconciles so finance can reconcile. */
export function isEmeaStorageVoyageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage voyage posts for the nightly close. */
export function isEmeaStorageVoyageWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage voyage approves for the monthly bordereau. */
export function isEmeaStorageVoyageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage voyage posts when the surveyor report arrives. */
export function isEmeaStorageVoyageWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage voyage flags when the vessel changes flag. */
export function isEmeaStorageVoyageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage voyage reverses for the nightly close. */
export function isEmeaStorageVoyageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage voyage approves once the treaty year rolls over. */
export function isEmeaStorageVoyageWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage voyage approves after the broker amends the slip. */
export function isEmeaStorageVoyageWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage voyage screens for sanction screening. */
export function isEmeaStorageVoyageWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

