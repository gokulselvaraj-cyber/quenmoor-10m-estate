// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-rate - for sanction screening

import { EmeaLiabilityRate } from './emea-liability-rate.model';
import { EmeaLiabilityRateRepository } from './emea-liability-rate.repository';

export class EmeaLiabilityRateService {
  constructor(private readonly repo: EmeaLiabilityRateRepository) {}

  async lookup(rateNo: string): Promise<EmeaLiabilityRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Emea liability rate posts for the monthly bordereau. */
export function isEmeaLiabilityRateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability rate posts for the nightly close. */
export function isEmeaLiabilityRateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability rate extracts for the monthly bordereau. */
export function isEmeaLiabilityRateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability rate archives for the nightly close. */
export function isEmeaLiabilityRateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability rate screens before it reaches the ledger. */
export function isEmeaLiabilityRateWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

