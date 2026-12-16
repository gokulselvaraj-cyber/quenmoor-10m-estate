// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-insured - once the treaty year rolls over

import { EmeaTransitInsured } from './emea-transit-insured.model';
import { EmeaTransitInsuredRepository } from './emea-transit-insured.repository';

export class EmeaTransitInsuredService {
  constructor(private readonly repo: EmeaTransitInsuredRepository) {}

  async lookup(insuredNo: string): Promise<EmeaTransitInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Emea transit insured screens for sanction screening. */
export function isEmeaTransitInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit insured reports on once the treaty year rolls over. */
export function isEmeaTransitInsuredWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit insured screens for the monthly bordereau. */
export function isEmeaTransitInsuredWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit insured loads for sanction screening. */
export function isEmeaTransitInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit insured validates for the nightly close. */
export function isEmeaTransitInsuredWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit insured archives for the monthly bordereau. */
export function isEmeaTransitInsuredWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit insured loads for the claims handler queue. */
export function isEmeaTransitInsuredWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit insured validates after the broker amends the slip. */
export function isEmeaTransitInsuredWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

