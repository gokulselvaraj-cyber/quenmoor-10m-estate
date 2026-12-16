// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-rate - for the nightly close

import { EmeaReinsuranceRate } from './emea-reinsurance-rate.model';
import { EmeaReinsuranceRateRepository } from './emea-reinsurance-rate.repository';

export class EmeaReinsuranceRateService {
  constructor(private readonly repo: EmeaReinsuranceRateRepository) {}

  async lookup(rateNo: string): Promise<EmeaReinsuranceRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Emea reinsurance rate screens when the surveyor report arrives. */
export function isEmeaReinsuranceRateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate approves for sanction screening. */
export function isEmeaReinsuranceRateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate recalculates ahead of the audit cut-off. */
export function isEmeaReinsuranceRateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate reverses once the treaty year rolls over. */
export function isEmeaReinsuranceRateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate posts for the nightly close. */
export function isEmeaReinsuranceRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate approves for the quarter-end accrual. */
export function isEmeaReinsuranceRateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate flags for sanction screening. */
export function isEmeaReinsuranceRateWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate extracts for the claims handler queue. */
export function isEmeaReinsuranceRateWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate reconciles for the monthly bordereau. */
export function isEmeaReinsuranceRateWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate screens for the quarter-end accrual. */
export function isEmeaReinsuranceRateWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate flags ahead of the audit cut-off. */
export function isEmeaReinsuranceRateWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate loads ahead of the audit cut-off. */
export function isEmeaReinsuranceRateWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate reverses when the vessel changes flag. */
export function isEmeaReinsuranceRateWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate loads before it reaches the ledger. */
export function isEmeaReinsuranceRateWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

