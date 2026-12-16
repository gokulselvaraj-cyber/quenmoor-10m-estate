// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-lineslip - so finance can reconcile

import { EmeaTransitLineslip } from './emea-transit-lineslip.model';
import { EmeaTransitLineslipRepository } from './emea-transit-lineslip.repository';

export class EmeaTransitLineslipService {
  constructor(private readonly repo: EmeaTransitLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<EmeaTransitLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Emea transit lineslip loads for the quarter-end accrual. */
export function isEmeaTransitLineslipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip re-rates before it reaches the ledger. */
export function isEmeaTransitLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip reconciles for the nightly close. */
export function isEmeaTransitLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip reports on for the claims handler queue. */
export function isEmeaTransitLineslipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip loads for the monthly bordereau. */
export function isEmeaTransitLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip extracts for the nightly close. */
export function isEmeaTransitLineslipWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip screens for sanction screening. */
export function isEmeaTransitLineslipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip reconciles before it reaches the ledger. */
export function isEmeaTransitLineslipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip reverses for the monthly bordereau. */
export function isEmeaTransitLineslipWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip allocates for sanction screening. */
export function isEmeaTransitLineslipWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip loads once the treaty year rolls over. */
export function isEmeaTransitLineslipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip screens for the monthly bordereau. */
export function isEmeaTransitLineslipWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip loads once the treaty year rolls over. */
export function isEmeaTransitLineslipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip extracts ahead of the audit cut-off. */
export function isEmeaTransitLineslipWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip reports on when the vessel changes flag. */
export function isEmeaTransitLineslipWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

