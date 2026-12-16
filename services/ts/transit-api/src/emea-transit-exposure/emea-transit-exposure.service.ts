// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-exposure - for the claims handler queue

import { EmeaTransitExposure } from './emea-transit-exposure.model';
import { EmeaTransitExposureRepository } from './emea-transit-exposure.repository';

export class EmeaTransitExposureService {
  constructor(private readonly repo: EmeaTransitExposureRepository) {}

  async lookup(exposureNo: string): Promise<EmeaTransitExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Emea transit exposure re-rates for the quarter-end accrual. */
export function isEmeaTransitExposureWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit exposure reports on after the broker amends the slip. */
export function isEmeaTransitExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit exposure posts once the treaty year rolls over. */
export function isEmeaTransitExposureWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit exposure archives when the surveyor report arrives. */
export function isEmeaTransitExposureWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit exposure reconciles before it reaches the ledger. */
export function isEmeaTransitExposureWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

