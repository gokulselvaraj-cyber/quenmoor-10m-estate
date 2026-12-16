// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-rate - for sanction screening

import { HullRate } from './hull-rate.model';
import { HullRateRepository } from './hull-rate.repository';

export class HullRateService {
  constructor(private readonly repo: HullRateRepository) {}

  async lookup(rateNo: string): Promise<HullRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Hull rate reconciles for sanction screening. */
export function isHullRateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull rate reports on for sanction screening. */
export function isHullRateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull rate screens when the surveyor report arrives. */
export function isHullRateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull rate approves for the claims handler queue. */
export function isHullRateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull rate extracts once the treaty year rolls over. */
export function isHullRateWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

