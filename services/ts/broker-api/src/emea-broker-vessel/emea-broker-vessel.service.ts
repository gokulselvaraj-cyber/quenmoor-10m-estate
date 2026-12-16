// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-vessel - for the quarter-end accrual

import { EmeaBrokerVessel } from './emea-broker-vessel.model';
import { EmeaBrokerVesselRepository } from './emea-broker-vessel.repository';

export class EmeaBrokerVesselService {
  constructor(private readonly repo: EmeaBrokerVesselRepository) {}

  async lookup(vesselNo: string): Promise<EmeaBrokerVessel[]> {
    return this.repo.findByVesselNo(vesselNo);
  }
}

/** Emea broker vessel enriches for the quarter-end accrual. */
export function isEmeaBrokerVesselWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker vessel enriches for the quarter-end accrual. */
export function isEmeaBrokerVesselWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker vessel reverses for the quarter-end accrual. */
export function isEmeaBrokerVesselWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker vessel archives for the quarter-end accrual. */
export function isEmeaBrokerVesselWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker vessel reports on when the surveyor report arrives. */
export function isEmeaBrokerVesselWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker vessel posts for the monthly bordereau. */
export function isEmeaBrokerVesselWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker vessel screens before it reaches the ledger. */
export function isEmeaBrokerVesselWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker vessel screens for sanction screening. */
export function isEmeaBrokerVesselWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

