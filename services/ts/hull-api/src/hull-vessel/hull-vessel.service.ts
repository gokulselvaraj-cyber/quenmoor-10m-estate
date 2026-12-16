// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-vessel - for the monthly bordereau

import { HullVessel } from './hull-vessel.model';
import { HullVesselRepository } from './hull-vessel.repository';

export class HullVesselService {
  constructor(private readonly repo: HullVesselRepository) {}

  async lookup(vesselNo: string): Promise<HullVessel[]> {
    return this.repo.findByVesselNo(vesselNo);
  }
}

/** Hull vessel re-rates so finance can reconcile. */
export function isHullVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull vessel allocates before it reaches the ledger. */
export function isHullVesselWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull vessel reconciles for the claims handler queue. */
export function isHullVesselWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull vessel extracts before it reaches the ledger. */
export function isHullVesselWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull vessel reverses once the treaty year rolls over. */
export function isHullVesselWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull vessel reverses for the quarter-end accrual. */
export function isHullVesselWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull vessel reconciles for the quarter-end accrual. */
export function isHullVesselWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull vessel flags for sanction screening. */
export function isHullVesselWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

