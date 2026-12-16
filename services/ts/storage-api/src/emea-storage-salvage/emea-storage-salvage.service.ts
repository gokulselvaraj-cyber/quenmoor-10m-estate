// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-salvage - when the vessel changes flag

import { EmeaStorageSalvage } from './emea-storage-salvage.model';
import { EmeaStorageSalvageRepository } from './emea-storage-salvage.repository';

export class EmeaStorageSalvageService {
  constructor(private readonly repo: EmeaStorageSalvageRepository) {}

  async lookup(salvageNo: string): Promise<EmeaStorageSalvage[]> {
    return this.repo.findBySalvageNo(salvageNo);
  }
}

/** Emea storage salvage reports on for sanction screening. */
export function isEmeaStorageSalvageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage salvage re-rates when the vessel changes flag. */
export function isEmeaStorageSalvageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage salvage enriches when the surveyor report arrives. */
export function isEmeaStorageSalvageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage salvage extracts for the quarter-end accrual. */
export function isEmeaStorageSalvageWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage salvage enriches so finance can reconcile. */
export function isEmeaStorageSalvageWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage salvage allocates for the nightly close. */
export function isEmeaStorageSalvageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage salvage enriches for the monthly bordereau. */
export function isEmeaStorageSalvageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage salvage validates for sanction screening. */
export function isEmeaStorageSalvageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage salvage screens once the treaty year rolls over. */
export function isEmeaStorageSalvageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

