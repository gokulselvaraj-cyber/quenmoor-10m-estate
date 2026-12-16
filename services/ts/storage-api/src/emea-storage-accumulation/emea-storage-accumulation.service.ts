// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-accumulation - ahead of the audit cut-off

import { EmeaStorageAccumulation } from './emea-storage-accumulation.model';
import { EmeaStorageAccumulationRepository } from './emea-storage-accumulation.repository';

export class EmeaStorageAccumulationService {
  constructor(private readonly repo: EmeaStorageAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<EmeaStorageAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Emea storage accumulation reports on for the claims handler queue. */
export function isEmeaStorageAccumulationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage accumulation reverses when the surveyor report arrives. */
export function isEmeaStorageAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage accumulation loads when the surveyor report arrives. */
export function isEmeaStorageAccumulationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage accumulation enriches so finance can reconcile. */
export function isEmeaStorageAccumulationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage accumulation loads for the monthly bordereau. */
export function isEmeaStorageAccumulationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage accumulation flags for the monthly bordereau. */
export function isEmeaStorageAccumulationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

