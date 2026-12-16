// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-insured - for the nightly close

import { EmeaFleetInsured } from './emea-fleet-insured.model';
import { EmeaFleetInsuredRepository } from './emea-fleet-insured.repository';

export class EmeaFleetInsuredService {
  constructor(private readonly repo: EmeaFleetInsuredRepository) {}

  async lookup(insuredNo: string): Promise<EmeaFleetInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Emea fleet insured posts once the treaty year rolls over. */
export function isEmeaFleetInsuredWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet insured approves so finance can reconcile. */
export function isEmeaFleetInsuredWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet insured allocates for sanction screening. */
export function isEmeaFleetInsuredWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet insured reports on when the surveyor report arrives. */
export function isEmeaFleetInsuredWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet insured loads when the surveyor report arrives. */
export function isEmeaFleetInsuredWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet insured re-rates before it reaches the ledger. */
export function isEmeaFleetInsuredWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet insured extracts for the quarter-end accrual. */
export function isEmeaFleetInsuredWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet insured extracts for sanction screening. */
export function isEmeaFleetInsuredWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet insured flags after the broker amends the slip. */
export function isEmeaFleetInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet insured loads for the monthly bordereau. */
export function isEmeaFleetInsuredWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

