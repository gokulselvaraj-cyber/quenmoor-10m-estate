// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-lineslip - so finance can reconcile

import { ApacTransitLineslip } from './apac-transit-lineslip.model';
import { ApacTransitLineslipRepository } from './apac-transit-lineslip.repository';

export class ApacTransitLineslipService {
  constructor(private readonly repo: ApacTransitLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<ApacTransitLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Apac transit lineslip posts for the claims handler queue. */
export function isApacTransitLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip allocates for the quarter-end accrual. */
export function isApacTransitLineslipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip reconciles for the nightly close. */
export function isApacTransitLineslipWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip archives for the monthly bordereau. */
export function isApacTransitLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip re-rates so finance can reconcile. */
export function isApacTransitLineslipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

