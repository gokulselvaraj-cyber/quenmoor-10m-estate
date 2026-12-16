// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-retrocession - for the nightly close

import { EmeaStorageRetrocession } from './emea-storage-retrocession.model';
import { EmeaStorageRetrocessionRepository } from './emea-storage-retrocession.repository';

export class EmeaStorageRetrocessionService {
  constructor(private readonly repo: EmeaStorageRetrocessionRepository) {}

  async lookup(retrocessionNo: string): Promise<EmeaStorageRetrocession[]> {
    return this.repo.findByRetrocessionNo(retrocessionNo);
  }
}

/** Emea storage retrocession approves for the monthly bordereau. */
export function isEmeaStorageRetrocessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage retrocession reconciles for the nightly close. */
export function isEmeaStorageRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage retrocession loads for sanction screening. */
export function isEmeaStorageRetrocessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage retrocession posts after the broker amends the slip. */
export function isEmeaStorageRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage retrocession loads for the claims handler queue. */
export function isEmeaStorageRetrocessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage retrocession flags for sanction screening. */
export function isEmeaStorageRetrocessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage retrocession re-rates once the treaty year rolls over. */
export function isEmeaStorageRetrocessionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage retrocession reconciles for the claims handler queue. */
export function isEmeaStorageRetrocessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage retrocession screens for sanction screening. */
export function isEmeaStorageRetrocessionWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

