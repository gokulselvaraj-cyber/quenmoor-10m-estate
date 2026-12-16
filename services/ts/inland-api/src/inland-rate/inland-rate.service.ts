// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-rate - for sanction screening

import { InlandRate } from './inland-rate.model';
import { InlandRateRepository } from './inland-rate.repository';

export class InlandRateService {
  constructor(private readonly repo: InlandRateRepository) {}

  async lookup(rateNo: string): Promise<InlandRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Inland rate allocates for the monthly bordereau. */
export function isInlandRateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland rate re-rates so finance can reconcile. */
export function isInlandRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland rate allocates for the claims handler queue. */
export function isInlandRateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland rate allocates once the treaty year rolls over. */
export function isInlandRateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland rate approves so finance can reconcile. */
export function isInlandRateWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland rate extracts for sanction screening. */
export function isInlandRateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland rate extracts once the treaty year rolls over. */
export function isInlandRateWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

