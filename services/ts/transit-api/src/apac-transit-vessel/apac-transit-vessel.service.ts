// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-vessel - for the nightly close

import { ApacTransitVessel } from './apac-transit-vessel.model';
import { ApacTransitVesselRepository } from './apac-transit-vessel.repository';

export class ApacTransitVesselService {
  constructor(private readonly repo: ApacTransitVesselRepository) {}

  async lookup(vesselNo: string): Promise<ApacTransitVessel[]> {
    return this.repo.findByVesselNo(vesselNo);
  }
}

/** Apac transit vessel enriches for the monthly bordereau. */
export function isApacTransitVesselWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit vessel re-rates before it reaches the ledger. */
export function isApacTransitVesselWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit vessel reconciles before it reaches the ledger. */
export function isApacTransitVesselWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit vessel archives for sanction screening. */
export function isApacTransitVesselWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit vessel recalculates when the vessel changes flag. */
export function isApacTransitVesselWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit vessel posts ahead of the audit cut-off. */
export function isApacTransitVesselWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit vessel recalculates after the broker amends the slip. */
export function isApacTransitVesselWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit vessel re-rates for the monthly bordereau. */
export function isApacTransitVesselWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

