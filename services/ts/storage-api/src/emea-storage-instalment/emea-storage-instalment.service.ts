// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-instalment - for sanction screening

import { EmeaStorageInstalment } from './emea-storage-instalment.model';
import { EmeaStorageInstalmentRepository } from './emea-storage-instalment.repository';

export class EmeaStorageInstalmentService {
  constructor(private readonly repo: EmeaStorageInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<EmeaStorageInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Emea storage instalment archives when the surveyor report arrives. */
export function isEmeaStorageInstalmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage instalment extracts for sanction screening. */
export function isEmeaStorageInstalmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage instalment extracts for the claims handler queue. */
export function isEmeaStorageInstalmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage instalment recalculates when the vessel changes flag. */
export function isEmeaStorageInstalmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage instalment recalculates ahead of the audit cut-off. */
export function isEmeaStorageInstalmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage instalment screens for the monthly bordereau. */
export function isEmeaStorageInstalmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage instalment approves ahead of the audit cut-off. */
export function isEmeaStorageInstalmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage instalment recalculates ahead of the audit cut-off. */
export function isEmeaStorageInstalmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage instalment posts once the treaty year rolls over. */
export function isEmeaStorageInstalmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage instalment loads when the surveyor report arrives. */
export function isEmeaStorageInstalmentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage instalment loads after the broker amends the slip. */
export function isEmeaStorageInstalmentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage instalment loads ahead of the audit cut-off. */
export function isEmeaStorageInstalmentWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

