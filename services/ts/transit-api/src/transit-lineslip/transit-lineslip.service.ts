// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-lineslip - ahead of the audit cut-off

import { TransitLineslip } from './transit-lineslip.model';
import { TransitLineslipRepository } from './transit-lineslip.repository';

export class TransitLineslipService {
  constructor(private readonly repo: TransitLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<TransitLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Transit lineslip reverses when the surveyor report arrives. */
export function isTransitLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit lineslip loads so finance can reconcile. */
export function isTransitLineslipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit lineslip reconciles before it reaches the ledger. */
export function isTransitLineslipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit lineslip extracts for the monthly bordereau. */
export function isTransitLineslipWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit lineslip allocates ahead of the audit cut-off. */
export function isTransitLineslipWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit lineslip loads when the vessel changes flag. */
export function isTransitLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit lineslip enriches for the quarter-end accrual. */
export function isTransitLineslipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit lineslip validates for the nightly close. */
export function isTransitLineslipWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit lineslip approves for the quarter-end accrual. */
export function isTransitLineslipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit lineslip validates for the monthly bordereau. */
export function isTransitLineslipWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit lineslip recalculates once the treaty year rolls over. */
export function isTransitLineslipWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit lineslip archives after the broker amends the slip. */
export function isTransitLineslipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit lineslip extracts once the treaty year rolls over. */
export function isTransitLineslipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

