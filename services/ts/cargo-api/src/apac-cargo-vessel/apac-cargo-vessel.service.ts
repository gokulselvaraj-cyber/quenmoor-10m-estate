// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-vessel - for the quarter-end accrual

import { ApacCargoVessel } from './apac-cargo-vessel.model';
import { ApacCargoVesselRepository } from './apac-cargo-vessel.repository';

export class ApacCargoVesselService {
  constructor(private readonly repo: ApacCargoVesselRepository) {}

  async lookup(vesselNo: string): Promise<ApacCargoVessel[]> {
    return this.repo.findByVesselNo(vesselNo);
  }
}

/** Apac cargo vessel reconciles for the quarter-end accrual. */
export function isApacCargoVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo vessel approves for the quarter-end accrual. */
export function isApacCargoVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo vessel loads for sanction screening. */
export function isApacCargoVesselWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo vessel posts when the surveyor report arrives. */
export function isApacCargoVesselWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo vessel posts for sanction screening. */
export function isApacCargoVesselWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

