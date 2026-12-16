// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-vessel - for the nightly close

import { EmeaProjectVessel } from './emea-project-vessel.model';
import { EmeaProjectVesselRepository } from './emea-project-vessel.repository';

export class EmeaProjectVesselService {
  constructor(private readonly repo: EmeaProjectVesselRepository) {}

  async lookup(vesselNo: string): Promise<EmeaProjectVessel[]> {
    return this.repo.findByVesselNo(vesselNo);
  }
}

/** Emea project vessel archives for the claims handler queue. */
export function isEmeaProjectVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project vessel reports on after the broker amends the slip. */
export function isEmeaProjectVesselWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project vessel flags so finance can reconcile. */
export function isEmeaProjectVesselWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project vessel allocates for the nightly close. */
export function isEmeaProjectVesselWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project vessel approves for the claims handler queue. */
export function isEmeaProjectVesselWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project vessel screens ahead of the audit cut-off. */
export function isEmeaProjectVesselWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project vessel archives for the quarter-end accrual. */
export function isEmeaProjectVesselWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

