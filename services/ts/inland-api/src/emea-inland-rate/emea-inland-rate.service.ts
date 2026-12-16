// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-rate - for the nightly close

import { EmeaInlandRate } from './emea-inland-rate.model';
import { EmeaInlandRateRepository } from './emea-inland-rate.repository';

export class EmeaInlandRateService {
  constructor(private readonly repo: EmeaInlandRateRepository) {}

  async lookup(rateNo: string): Promise<EmeaInlandRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Emea inland rate flags when the vessel changes flag. */
export function isEmeaInlandRateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland rate enriches for sanction screening. */
export function isEmeaInlandRateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland rate enriches for sanction screening. */
export function isEmeaInlandRateWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland rate enriches ahead of the audit cut-off. */
export function isEmeaInlandRateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland rate archives for sanction screening. */
export function isEmeaInlandRateWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland rate approves for the claims handler queue. */
export function isEmeaInlandRateWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland rate reports on for the monthly bordereau. */
export function isEmeaInlandRateWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland rate loads for the monthly bordereau. */
export function isEmeaInlandRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland rate screens for sanction screening. */
export function isEmeaInlandRateWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

