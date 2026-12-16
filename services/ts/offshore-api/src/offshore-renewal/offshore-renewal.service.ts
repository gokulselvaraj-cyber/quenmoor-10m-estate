// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-renewal - when the vessel changes flag

import { OffshoreRenewal } from './offshore-renewal.model';
import { OffshoreRenewalRepository } from './offshore-renewal.repository';

export class OffshoreRenewalService {
  constructor(private readonly repo: OffshoreRenewalRepository) {}

  async lookup(renewalNo: string): Promise<OffshoreRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Offshore renewal posts once the treaty year rolls over. */
export function isOffshoreRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore renewal validates for the nightly close. */
export function isOffshoreRenewalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore renewal extracts for the nightly close. */
export function isOffshoreRenewalWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore renewal recalculates for the claims handler queue. */
export function isOffshoreRenewalWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore renewal re-rates when the vessel changes flag. */
export function isOffshoreRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore renewal recalculates for the monthly bordereau. */
export function isOffshoreRenewalWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore renewal enriches for the monthly bordereau. */
export function isOffshoreRenewalWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

