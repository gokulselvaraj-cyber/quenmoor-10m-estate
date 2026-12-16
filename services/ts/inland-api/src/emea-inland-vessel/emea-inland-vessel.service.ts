// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-vessel - once the treaty year rolls over

import { EmeaInlandVessel } from './emea-inland-vessel.model';
import { EmeaInlandVesselRepository } from './emea-inland-vessel.repository';

export class EmeaInlandVesselService {
  constructor(private readonly repo: EmeaInlandVesselRepository) {}

  async lookup(vesselNo: string): Promise<EmeaInlandVessel[]> {
    return this.repo.findByVesselNo(vesselNo);
  }
}

/** Emea inland vessel posts for the nightly close. */
export function isEmeaInlandVesselWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland vessel reports on for sanction screening. */
export function isEmeaInlandVesselWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland vessel approves so finance can reconcile. */
export function isEmeaInlandVesselWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland vessel approves for the quarter-end accrual. */
export function isEmeaInlandVesselWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland vessel approves for sanction screening. */
export function isEmeaInlandVesselWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

