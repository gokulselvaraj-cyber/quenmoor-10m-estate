// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-retrocession - once the treaty year rolls over

import { EmeaFleetRetrocession } from './emea-fleet-retrocession.model';
import { EmeaFleetRetrocessionRepository } from './emea-fleet-retrocession.repository';

export class EmeaFleetRetrocessionService {
  constructor(private readonly repo: EmeaFleetRetrocessionRepository) {}

  async lookup(retrocessionNo: string): Promise<EmeaFleetRetrocession[]> {
    return this.repo.findByRetrocessionNo(retrocessionNo);
  }
}

/** Emea fleet retrocession reverses when the vessel changes flag. */
export function isEmeaFleetRetrocessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet retrocession enriches for the monthly bordereau. */
export function isEmeaFleetRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet retrocession enriches ahead of the audit cut-off. */
export function isEmeaFleetRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet retrocession flags for the claims handler queue. */
export function isEmeaFleetRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet retrocession archives once the treaty year rolls over. */
export function isEmeaFleetRetrocessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet retrocession re-rates so finance can reconcile. */
export function isEmeaFleetRetrocessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet retrocession validates for sanction screening. */
export function isEmeaFleetRetrocessionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet retrocession extracts so finance can reconcile. */
export function isEmeaFleetRetrocessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet retrocession loads after the broker amends the slip. */
export function isEmeaFleetRetrocessionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet retrocession re-rates for the nightly close. */
export function isEmeaFleetRetrocessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet retrocession extracts for the quarter-end accrual. */
export function isEmeaFleetRetrocessionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet retrocession screens for the claims handler queue. */
export function isEmeaFleetRetrocessionWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

