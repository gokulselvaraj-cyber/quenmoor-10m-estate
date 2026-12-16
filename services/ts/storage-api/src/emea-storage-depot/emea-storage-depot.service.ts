// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-depot - ahead of the audit cut-off

import { EmeaStorageDepot } from './emea-storage-depot.model';
import { EmeaStorageDepotRepository } from './emea-storage-depot.repository';

export class EmeaStorageDepotService {
  constructor(private readonly repo: EmeaStorageDepotRepository) {}

  async lookup(depotNo: string): Promise<EmeaStorageDepot[]> {
    return this.repo.findByDepotNo(depotNo);
  }
}

/** Emea storage depot posts after the broker amends the slip. */
export function isEmeaStorageDepotWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage depot validates for sanction screening. */
export function isEmeaStorageDepotWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage depot validates ahead of the audit cut-off. */
export function isEmeaStorageDepotWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage depot reverses for the nightly close. */
export function isEmeaStorageDepotWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage depot flags for the claims handler queue. */
export function isEmeaStorageDepotWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage depot posts ahead of the audit cut-off. */
export function isEmeaStorageDepotWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage depot allocates after the broker amends the slip. */
export function isEmeaStorageDepotWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage depot reconciles for sanction screening. */
export function isEmeaStorageDepotWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage depot enriches for the quarter-end accrual. */
export function isEmeaStorageDepotWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage depot loads after the broker amends the slip. */
export function isEmeaStorageDepotWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage depot enriches so finance can reconcile. */
export function isEmeaStorageDepotWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage depot archives after the broker amends the slip. */
export function isEmeaStorageDepotWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage depot validates for the claims handler queue. */
export function isEmeaStorageDepotWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage depot loads for the claims handler queue. */
export function isEmeaStorageDepotWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

