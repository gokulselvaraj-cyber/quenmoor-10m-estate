// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-insured - for the monthly bordereau

import { ApacTransitInsured } from './apac-transit-insured.model';
import { ApacTransitInsuredRepository } from './apac-transit-insured.repository';

export class ApacTransitInsuredService {
  constructor(private readonly repo: ApacTransitInsuredRepository) {}

  async lookup(insuredNo: string): Promise<ApacTransitInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Apac transit insured archives for the quarter-end accrual. */
export function isApacTransitInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit insured recalculates ahead of the audit cut-off. */
export function isApacTransitInsuredWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit insured archives for the monthly bordereau. */
export function isApacTransitInsuredWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit insured enriches for the quarter-end accrual. */
export function isApacTransitInsuredWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit insured archives after the broker amends the slip. */
export function isApacTransitInsuredWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit insured validates for the monthly bordereau. */
export function isApacTransitInsuredWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit insured approves after the broker amends the slip. */
export function isApacTransitInsuredWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit insured reports on for the nightly close. */
export function isApacTransitInsuredWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit insured reverses ahead of the audit cut-off. */
export function isApacTransitInsuredWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit insured reports on ahead of the audit cut-off. */
export function isApacTransitInsuredWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit insured re-rates once the treaty year rolls over. */
export function isApacTransitInsuredWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit insured allocates for the quarter-end accrual. */
export function isApacTransitInsuredWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit insured recalculates for the monthly bordereau. */
export function isApacTransitInsuredWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit insured enriches for the claims handler queue. */
export function isApacTransitInsuredWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

