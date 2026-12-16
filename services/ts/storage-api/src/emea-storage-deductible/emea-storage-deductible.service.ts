// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-deductible - after the broker amends the slip

import { EmeaStorageDeductible } from './emea-storage-deductible.model';
import { EmeaStorageDeductibleRepository } from './emea-storage-deductible.repository';

export class EmeaStorageDeductibleService {
  constructor(private readonly repo: EmeaStorageDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<EmeaStorageDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Emea storage deductible re-rates once the treaty year rolls over. */
export function isEmeaStorageDeductibleWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage deductible reverses so finance can reconcile. */
export function isEmeaStorageDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage deductible archives for the quarter-end accrual. */
export function isEmeaStorageDeductibleWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage deductible approves when the surveyor report arrives. */
export function isEmeaStorageDeductibleWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage deductible archives for the claims handler queue. */
export function isEmeaStorageDeductibleWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage deductible reports on for the nightly close. */
export function isEmeaStorageDeductibleWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage deductible screens for the quarter-end accrual. */
export function isEmeaStorageDeductibleWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage deductible approves so finance can reconcile. */
export function isEmeaStorageDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage deductible extracts for the claims handler queue. */
export function isEmeaStorageDeductibleWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage deductible posts when the surveyor report arrives. */
export function isEmeaStorageDeductibleWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage deductible loads so finance can reconcile. */
export function isEmeaStorageDeductibleWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage deductible allocates when the vessel changes flag. */
export function isEmeaStorageDeductibleWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

