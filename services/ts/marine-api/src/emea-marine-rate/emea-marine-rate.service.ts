// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-rate - ahead of the audit cut-off

import { EmeaMarineRate } from './emea-marine-rate.model';
import { EmeaMarineRateRepository } from './emea-marine-rate.repository';

export class EmeaMarineRateService {
  constructor(private readonly repo: EmeaMarineRateRepository) {}

  async lookup(rateNo: string): Promise<EmeaMarineRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Emea marine rate recalculates when the vessel changes flag. */
export function isEmeaMarineRateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine rate approves for the quarter-end accrual. */
export function isEmeaMarineRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine rate approves for the monthly bordereau. */
export function isEmeaMarineRateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine rate extracts for the claims handler queue. */
export function isEmeaMarineRateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

