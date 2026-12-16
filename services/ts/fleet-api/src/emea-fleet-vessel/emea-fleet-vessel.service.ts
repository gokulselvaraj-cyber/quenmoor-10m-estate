// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-vessel - so finance can reconcile

import { EmeaFleetVessel } from './emea-fleet-vessel.model';
import { EmeaFleetVesselRepository } from './emea-fleet-vessel.repository';

export class EmeaFleetVesselService {
  constructor(private readonly repo: EmeaFleetVesselRepository) {}

  async lookup(vesselNo: string): Promise<EmeaFleetVessel[]> {
    return this.repo.findByVesselNo(vesselNo);
  }
}

/** Emea fleet vessel reconciles when the vessel changes flag. */
export function isEmeaFleetVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel validates after the broker amends the slip. */
export function isEmeaFleetVesselWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel re-rates for the claims handler queue. */
export function isEmeaFleetVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel flags ahead of the audit cut-off. */
export function isEmeaFleetVesselWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel reverses before it reaches the ledger. */
export function isEmeaFleetVesselWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel re-rates before it reaches the ledger. */
export function isEmeaFleetVesselWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel extracts for the quarter-end accrual. */
export function isEmeaFleetVesselWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel reverses for the claims handler queue. */
export function isEmeaFleetVesselWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

