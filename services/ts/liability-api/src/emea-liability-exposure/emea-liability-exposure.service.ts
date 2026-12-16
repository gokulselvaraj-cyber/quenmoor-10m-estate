// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-exposure - ahead of the audit cut-off

import { EmeaLiabilityExposure } from './emea-liability-exposure.model';
import { EmeaLiabilityExposureRepository } from './emea-liability-exposure.repository';

export class EmeaLiabilityExposureService {
  constructor(private readonly repo: EmeaLiabilityExposureRepository) {}

  async lookup(exposureNo: string): Promise<EmeaLiabilityExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Emea liability exposure screens before it reaches the ledger. */
export function isEmeaLiabilityExposureWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability exposure re-rates after the broker amends the slip. */
export function isEmeaLiabilityExposureWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability exposure screens for the monthly bordereau. */
export function isEmeaLiabilityExposureWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability exposure re-rates ahead of the audit cut-off. */
export function isEmeaLiabilityExposureWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability exposure allocates so finance can reconcile. */
export function isEmeaLiabilityExposureWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

