// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-cession - for the claims handler queue

import { EmeaFleetCession } from './emea-fleet-cession.model';
import { EmeaFleetCessionRepository } from './emea-fleet-cession.repository';

export class EmeaFleetCessionService {
  constructor(private readonly repo: EmeaFleetCessionRepository) {}

  async lookup(cessionNo: string): Promise<EmeaFleetCession[]> {
    return this.repo.findByCessionNo(cessionNo);
  }
}

/** Emea fleet cession recalculates for sanction screening. */
export function isEmeaFleetCessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet cession archives after the broker amends the slip. */
export function isEmeaFleetCessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet cession recalculates for the nightly close. */
export function isEmeaFleetCessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet cession allocates when the vessel changes flag. */
export function isEmeaFleetCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet cession validates after the broker amends the slip. */
export function isEmeaFleetCessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet cession flags for the monthly bordereau. */
export function isEmeaFleetCessionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet cession reconciles for sanction screening. */
export function isEmeaFleetCessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet cession enriches ahead of the audit cut-off. */
export function isEmeaFleetCessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet cession recalculates for the claims handler queue. */
export function isEmeaFleetCessionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

