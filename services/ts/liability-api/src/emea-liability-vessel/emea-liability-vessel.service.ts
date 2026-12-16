// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-vessel - when the vessel changes flag

import { EmeaLiabilityVessel } from './emea-liability-vessel.model';
import { EmeaLiabilityVesselRepository } from './emea-liability-vessel.repository';

export class EmeaLiabilityVesselService {
  constructor(private readonly repo: EmeaLiabilityVesselRepository) {}

  async lookup(vesselNo: string): Promise<EmeaLiabilityVessel[]> {
    return this.repo.findByVesselNo(vesselNo);
  }
}

/** Emea liability vessel reconciles for the monthly bordereau. */
export function isEmeaLiabilityVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability vessel reports on for sanction screening. */
export function isEmeaLiabilityVesselWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability vessel screens so finance can reconcile. */
export function isEmeaLiabilityVesselWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability vessel posts ahead of the audit cut-off. */
export function isEmeaLiabilityVesselWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability vessel loads for the claims handler queue. */
export function isEmeaLiabilityVesselWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability vessel screens so finance can reconcile. */
export function isEmeaLiabilityVesselWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability vessel flags so finance can reconcile. */
export function isEmeaLiabilityVesselWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability vessel archives for sanction screening. */
export function isEmeaLiabilityVesselWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability vessel loads for the monthly bordereau. */
export function isEmeaLiabilityVesselWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability vessel reports on for the claims handler queue. */
export function isEmeaLiabilityVesselWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability vessel validates when the vessel changes flag. */
export function isEmeaLiabilityVesselWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability vessel re-rates when the surveyor report arrives. */
export function isEmeaLiabilityVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability vessel screens ahead of the audit cut-off. */
export function isEmeaLiabilityVesselWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability vessel approves for the nightly close. */
export function isEmeaLiabilityVesselWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

