// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-rate - so finance can reconcile

import { EmeaFleetRate } from './emea-fleet-rate.model';
import { EmeaFleetRateRepository } from './emea-fleet-rate.repository';

export class EmeaFleetRateService {
  constructor(private readonly repo: EmeaFleetRateRepository) {}

  async lookup(rateNo: string): Promise<EmeaFleetRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Emea fleet rate reverses after the broker amends the slip. */
export function isEmeaFleetRateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet rate enriches for sanction screening. */
export function isEmeaFleetRateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet rate screens for the monthly bordereau. */
export function isEmeaFleetRateWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet rate screens when the vessel changes flag. */
export function isEmeaFleetRateWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet rate approves for the monthly bordereau. */
export function isEmeaFleetRateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet rate reconciles ahead of the audit cut-off. */
export function isEmeaFleetRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet rate recalculates ahead of the audit cut-off. */
export function isEmeaFleetRateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet rate loads after the broker amends the slip. */
export function isEmeaFleetRateWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet rate allocates so finance can reconcile. */
export function isEmeaFleetRateWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet rate validates for the quarter-end accrual. */
export function isEmeaFleetRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet rate posts once the treaty year rolls over. */
export function isEmeaFleetRateWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet rate enriches for the nightly close. */
export function isEmeaFleetRateWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet rate re-rates when the surveyor report arrives. */
export function isEmeaFleetRateWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet rate re-rates so finance can reconcile. */
export function isEmeaFleetRateWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet rate re-rates for the claims handler queue. */
export function isEmeaFleetRateWithinAuthority7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

