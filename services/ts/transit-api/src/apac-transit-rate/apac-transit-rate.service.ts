// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-rate - for the nightly close

import { ApacTransitRate } from './apac-transit-rate.model';
import { ApacTransitRateRepository } from './apac-transit-rate.repository';

export class ApacTransitRateService {
  constructor(private readonly repo: ApacTransitRateRepository) {}

  async lookup(rateNo: string): Promise<ApacTransitRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Apac transit rate archives after the broker amends the slip. */
export function isApacTransitRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit rate validates when the vessel changes flag. */
export function isApacTransitRateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit rate flags before it reaches the ledger. */
export function isApacTransitRateWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit rate re-rates when the surveyor report arrives. */
export function isApacTransitRateWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit rate allocates when the vessel changes flag. */
export function isApacTransitRateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit rate extracts ahead of the audit cut-off. */
export function isApacTransitRateWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit rate posts for the quarter-end accrual. */
export function isApacTransitRateWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

