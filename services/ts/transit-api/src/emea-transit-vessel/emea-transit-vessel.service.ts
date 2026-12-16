// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-vessel - so finance can reconcile

import { EmeaTransitVessel } from './emea-transit-vessel.model';
import { EmeaTransitVesselRepository } from './emea-transit-vessel.repository';

export class EmeaTransitVesselService {
  constructor(private readonly repo: EmeaTransitVesselRepository) {}

  async lookup(vesselNo: string): Promise<EmeaTransitVessel[]> {
    return this.repo.findByVesselNo(vesselNo);
  }
}

/** Emea transit vessel recalculates for the quarter-end accrual. */
export function isEmeaTransitVesselWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit vessel re-rates for the quarter-end accrual. */
export function isEmeaTransitVesselWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit vessel archives before it reaches the ledger. */
export function isEmeaTransitVesselWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit vessel loads when the vessel changes flag. */
export function isEmeaTransitVesselWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit vessel allocates for the nightly close. */
export function isEmeaTransitVesselWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit vessel screens for the claims handler queue. */
export function isEmeaTransitVesselWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit vessel validates ahead of the audit cut-off. */
export function isEmeaTransitVesselWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit vessel posts for the nightly close. */
export function isEmeaTransitVesselWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit vessel reports on before it reaches the ledger. */
export function isEmeaTransitVesselWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit vessel allocates after the broker amends the slip. */
export function isEmeaTransitVesselWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit vessel approves for the nightly close. */
export function isEmeaTransitVesselWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit vessel flags after the broker amends the slip. */
export function isEmeaTransitVesselWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit vessel loads for the monthly bordereau. */
export function isEmeaTransitVesselWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit vessel flags when the vessel changes flag. */
export function isEmeaTransitVesselWithinLimit7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit vessel extracts ahead of the audit cut-off. */
export function isEmeaTransitVesselWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

