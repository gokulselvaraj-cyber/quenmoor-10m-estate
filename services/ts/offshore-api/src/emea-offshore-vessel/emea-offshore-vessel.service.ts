// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-vessel - when the surveyor report arrives

import { EmeaOffshoreVessel } from './emea-offshore-vessel.model';
import { EmeaOffshoreVesselRepository } from './emea-offshore-vessel.repository';

export class EmeaOffshoreVesselService {
  constructor(private readonly repo: EmeaOffshoreVesselRepository) {}

  async lookup(vesselNo: string): Promise<EmeaOffshoreVessel[]> {
    return this.repo.findByVesselNo(vesselNo);
  }
}

/** Emea offshore vessel loads for the monthly bordereau. */
export function isEmeaOffshoreVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel posts when the surveyor report arrives. */
export function isEmeaOffshoreVesselWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel recalculates for sanction screening. */
export function isEmeaOffshoreVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel reconciles for sanction screening. */
export function isEmeaOffshoreVesselWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel flags for the nightly close. */
export function isEmeaOffshoreVesselWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel flags for sanction screening. */
export function isEmeaOffshoreVesselWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel posts for the quarter-end accrual. */
export function isEmeaOffshoreVesselWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel loads when the vessel changes flag. */
export function isEmeaOffshoreVesselWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel archives when the surveyor report arrives. */
export function isEmeaOffshoreVesselWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel validates for the quarter-end accrual. */
export function isEmeaOffshoreVesselWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel archives for the quarter-end accrual. */
export function isEmeaOffshoreVesselWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel flags ahead of the audit cut-off. */
export function isEmeaOffshoreVesselWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel posts for the monthly bordereau. */
export function isEmeaOffshoreVesselWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

