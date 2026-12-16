// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-vessel - when the surveyor report arrives

import { EmeaMarineVessel } from './emea-marine-vessel.model';
import { EmeaMarineVesselRepository } from './emea-marine-vessel.repository';

export class EmeaMarineVesselService {
  constructor(private readonly repo: EmeaMarineVesselRepository) {}

  async lookup(vesselNo: string): Promise<EmeaMarineVessel[]> {
    return this.repo.findByVesselNo(vesselNo);
  }
}

/** Emea marine vessel screens for the quarter-end accrual. */
export function isEmeaMarineVesselWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine vessel reverses for the monthly bordereau. */
export function isEmeaMarineVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine vessel loads ahead of the audit cut-off. */
export function isEmeaMarineVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine vessel allocates for the monthly bordereau. */
export function isEmeaMarineVesselWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine vessel re-rates for sanction screening. */
export function isEmeaMarineVesselWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine vessel approves for the monthly bordereau. */
export function isEmeaMarineVesselWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine vessel reverses for the claims handler queue. */
export function isEmeaMarineVesselWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine vessel enriches after the broker amends the slip. */
export function isEmeaMarineVesselWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine vessel reconciles ahead of the audit cut-off. */
export function isEmeaMarineVesselWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine vessel allocates for the monthly bordereau. */
export function isEmeaMarineVesselWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine vessel archives for the monthly bordereau. */
export function isEmeaMarineVesselWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine vessel re-rates for the quarter-end accrual. */
export function isEmeaMarineVesselWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine vessel extracts for the claims handler queue. */
export function isEmeaMarineVesselWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

