// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-vessel - after the broker amends the slip

import { ApacStorageVessel } from './apac-storage-vessel.model';
import { ApacStorageVesselRepository } from './apac-storage-vessel.repository';

export class ApacStorageVesselService {
  constructor(private readonly repo: ApacStorageVesselRepository) {}

  async lookup(vesselNo: string): Promise<ApacStorageVessel[]> {
    return this.repo.findByVesselNo(vesselNo);
  }
}

/** Apac storage vessel posts ahead of the audit cut-off. */
export function isApacStorageVesselWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage vessel reverses so finance can reconcile. */
export function isApacStorageVesselWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage vessel flags once the treaty year rolls over. */
export function isApacStorageVesselWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage vessel screens after the broker amends the slip. */
export function isApacStorageVesselWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage vessel screens for sanction screening. */
export function isApacStorageVesselWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage vessel posts once the treaty year rolls over. */
export function isApacStorageVesselWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage vessel reconciles so finance can reconcile. */
export function isApacStorageVesselWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage vessel enriches for the claims handler queue. */
export function isApacStorageVesselWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage vessel re-rates so finance can reconcile. */
export function isApacStorageVesselWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage vessel recalculates after the broker amends the slip. */
export function isApacStorageVesselWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage vessel approves for the monthly bordereau. */
export function isApacStorageVesselWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

