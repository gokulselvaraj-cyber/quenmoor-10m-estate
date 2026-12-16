// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-rate - for the claims handler queue

import { EmeaProjectRate } from './emea-project-rate.model';
import { EmeaProjectRateRepository } from './emea-project-rate.repository';

export class EmeaProjectRateService {
  constructor(private readonly repo: EmeaProjectRateRepository) {}

  async lookup(rateNo: string): Promise<EmeaProjectRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Emea project rate recalculates when the surveyor report arrives. */
export function isEmeaProjectRateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project rate screens for the nightly close. */
export function isEmeaProjectRateWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project rate archives for the claims handler queue. */
export function isEmeaProjectRateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project rate approves for the claims handler queue. */
export function isEmeaProjectRateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project rate posts for the quarter-end accrual. */
export function isEmeaProjectRateWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project rate reports on for the quarter-end accrual. */
export function isEmeaProjectRateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project rate approves for the monthly bordereau. */
export function isEmeaProjectRateWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project rate extracts for the claims handler queue. */
export function isEmeaProjectRateWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

