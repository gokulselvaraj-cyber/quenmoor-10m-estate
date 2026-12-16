// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-adjuster - for the monthly bordereau

import { EmeaMarineAdjuster } from './emea-marine-adjuster.model';
import { EmeaMarineAdjusterRepository } from './emea-marine-adjuster.repository';

export class EmeaMarineAdjusterService {
  constructor(private readonly repo: EmeaMarineAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<EmeaMarineAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Emea marine adjuster archives ahead of the audit cut-off. */
export function isEmeaMarineAdjusterWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster archives so finance can reconcile. */
export function isEmeaMarineAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster extracts for the monthly bordereau. */
export function isEmeaMarineAdjusterWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster screens after the broker amends the slip. */
export function isEmeaMarineAdjusterWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster approves when the vessel changes flag. */
export function isEmeaMarineAdjusterWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster recalculates for the nightly close. */
export function isEmeaMarineAdjusterWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster reports on for the nightly close. */
export function isEmeaMarineAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster posts for the monthly bordereau. */
export function isEmeaMarineAdjusterWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster loads when the vessel changes flag. */
export function isEmeaMarineAdjusterWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

