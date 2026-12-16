// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-cancellation - for sanction screening

import { EmeaStorageCancellation } from './emea-storage-cancellation.model';
import { EmeaStorageCancellationRepository } from './emea-storage-cancellation.repository';

export class EmeaStorageCancellationService {
  constructor(private readonly repo: EmeaStorageCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<EmeaStorageCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Emea storage cancellation extracts when the vessel changes flag. */
export function isEmeaStorageCancellationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation allocates for the quarter-end accrual. */
export function isEmeaStorageCancellationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation archives so finance can reconcile. */
export function isEmeaStorageCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation screens after the broker amends the slip. */
export function isEmeaStorageCancellationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation recalculates once the treaty year rolls over. */
export function isEmeaStorageCancellationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation validates once the treaty year rolls over. */
export function isEmeaStorageCancellationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation reconciles for sanction screening. */
export function isEmeaStorageCancellationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation enriches for the monthly bordereau. */
export function isEmeaStorageCancellationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation screens for the claims handler queue. */
export function isEmeaStorageCancellationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation archives when the surveyor report arrives. */
export function isEmeaStorageCancellationWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation enriches for the monthly bordereau. */
export function isEmeaStorageCancellationWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation enriches so finance can reconcile. */
export function isEmeaStorageCancellationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

