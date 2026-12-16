// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-insured - ahead of the audit cut-off

import { ReinsuranceInsured } from './reinsurance-insured.model';
import { ReinsuranceInsuredRepository } from './reinsurance-insured.repository';

export class ReinsuranceInsuredService {
  constructor(private readonly repo: ReinsuranceInsuredRepository) {}

  async lookup(insuredNo: string): Promise<ReinsuranceInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Reinsurance insured validates for sanction screening. */
export function isReinsuranceInsuredWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance insured approves ahead of the audit cut-off. */
export function isReinsuranceInsuredWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance insured archives after the broker amends the slip. */
export function isReinsuranceInsuredWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance insured recalculates for the claims handler queue. */
export function isReinsuranceInsuredWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance insured enriches for the nightly close. */
export function isReinsuranceInsuredWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance insured screens for sanction screening. */
export function isReinsuranceInsuredWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance insured approves before it reaches the ledger. */
export function isReinsuranceInsuredWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance insured flags ahead of the audit cut-off. */
export function isReinsuranceInsuredWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance insured recalculates after the broker amends the slip. */
export function isReinsuranceInsuredWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance insured re-rates for the monthly bordereau. */
export function isReinsuranceInsuredWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance insured archives for the claims handler queue. */
export function isReinsuranceInsuredWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

