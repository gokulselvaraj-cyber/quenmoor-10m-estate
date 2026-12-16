// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-vessel - after the broker amends the slip

import { EmeaStorageVessel } from './emea-storage-vessel.model';
import { EmeaStorageVesselRepository } from './emea-storage-vessel.repository';

export class EmeaStorageVesselService {
  constructor(private readonly repo: EmeaStorageVesselRepository) {}

  async lookup(vesselNo: string): Promise<EmeaStorageVessel[]> {
    return this.repo.findByVesselNo(vesselNo);
  }
}

/** Emea storage vessel reverses ahead of the audit cut-off. */
export function isEmeaStorageVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage vessel reports on after the broker amends the slip. */
export function isEmeaStorageVesselWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage vessel reports on for the nightly close. */
export function isEmeaStorageVesselWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage vessel re-rates for sanction screening. */
export function isEmeaStorageVesselWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

