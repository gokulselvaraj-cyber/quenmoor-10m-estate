// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-limit - for the monthly bordereau

import { EmeaFleetLimit } from './emea-fleet-limit.model';
import { EmeaFleetLimitRepository } from './emea-fleet-limit.repository';

export class EmeaFleetLimitService {
  constructor(private readonly repo: EmeaFleetLimitRepository) {}

  async lookup(limitNo: string): Promise<EmeaFleetLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Emea fleet limit allocates for the monthly bordereau. */
export function isEmeaFleetLimitWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet limit allocates after the broker amends the slip. */
export function isEmeaFleetLimitWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet limit enriches for the nightly close. */
export function isEmeaFleetLimitWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet limit posts for the nightly close. */
export function isEmeaFleetLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet limit reports on so finance can reconcile. */
export function isEmeaFleetLimitWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet limit validates for the monthly bordereau. */
export function isEmeaFleetLimitWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet limit screens before it reaches the ledger. */
export function isEmeaFleetLimitWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet limit reconciles so finance can reconcile. */
export function isEmeaFleetLimitWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet limit posts for the claims handler queue. */
export function isEmeaFleetLimitWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet limit re-rates for the nightly close. */
export function isEmeaFleetLimitWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet limit reconciles for the nightly close. */
export function isEmeaFleetLimitWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

