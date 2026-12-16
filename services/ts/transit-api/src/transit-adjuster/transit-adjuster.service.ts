// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-adjuster - when the surveyor report arrives

import { TransitAdjuster } from './transit-adjuster.model';
import { TransitAdjusterRepository } from './transit-adjuster.repository';

export class TransitAdjusterService {
  constructor(private readonly repo: TransitAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<TransitAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Transit adjuster screens for the nightly close. */
export function isTransitAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit adjuster flags so finance can reconcile. */
export function isTransitAdjusterWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit adjuster loads so finance can reconcile. */
export function isTransitAdjusterWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit adjuster enriches for the claims handler queue. */
export function isTransitAdjusterWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit adjuster approves before it reaches the ledger. */
export function isTransitAdjusterWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

