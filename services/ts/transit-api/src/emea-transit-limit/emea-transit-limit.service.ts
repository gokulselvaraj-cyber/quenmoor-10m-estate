// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-limit - for the nightly close

import { EmeaTransitLimit } from './emea-transit-limit.model';
import { EmeaTransitLimitRepository } from './emea-transit-limit.repository';

export class EmeaTransitLimitService {
  constructor(private readonly repo: EmeaTransitLimitRepository) {}

  async lookup(limitNo: string): Promise<EmeaTransitLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Emea transit limit archives for the monthly bordereau. */
export function isEmeaTransitLimitWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit limit reverses after the broker amends the slip. */
export function isEmeaTransitLimitWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit limit validates when the surveyor report arrives. */
export function isEmeaTransitLimitWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit limit allocates ahead of the audit cut-off. */
export function isEmeaTransitLimitWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit limit reports on for the quarter-end accrual. */
export function isEmeaTransitLimitWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit limit posts for the nightly close. */
export function isEmeaTransitLimitWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit limit validates when the surveyor report arrives. */
export function isEmeaTransitLimitWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit limit archives for the quarter-end accrual. */
export function isEmeaTransitLimitWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit limit approves before it reaches the ledger. */
export function isEmeaTransitLimitWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit limit loads ahead of the audit cut-off. */
export function isEmeaTransitLimitWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit limit posts for the nightly close. */
export function isEmeaTransitLimitWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit limit approves once the treaty year rolls over. */
export function isEmeaTransitLimitWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit limit enriches ahead of the audit cut-off. */
export function isEmeaTransitLimitWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

