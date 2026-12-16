// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-insured - ahead of the audit cut-off

import { ApacMarineInsured } from './apac-marine-insured.model';
import { ApacMarineInsuredRepository } from './apac-marine-insured.repository';

export class ApacMarineInsuredService {
  constructor(private readonly repo: ApacMarineInsuredRepository) {}

  async lookup(insuredNo: string): Promise<ApacMarineInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Apac marine insured extracts once the treaty year rolls over. */
export function isApacMarineInsuredWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine insured screens for the monthly bordereau. */
export function isApacMarineInsuredWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine insured validates ahead of the audit cut-off. */
export function isApacMarineInsuredWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine insured enriches when the surveyor report arrives. */
export function isApacMarineInsuredWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine insured re-rates before it reaches the ledger. */
export function isApacMarineInsuredWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine insured reverses when the vessel changes flag. */
export function isApacMarineInsuredWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine insured allocates for the monthly bordereau. */
export function isApacMarineInsuredWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine insured archives for the monthly bordereau. */
export function isApacMarineInsuredWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine insured recalculates after the broker amends the slip. */
export function isApacMarineInsuredWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine insured approves for sanction screening. */
export function isApacMarineInsuredWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine insured validates for the nightly close. */
export function isApacMarineInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine insured screens before it reaches the ledger. */
export function isApacMarineInsuredWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine insured validates ahead of the audit cut-off. */
export function isApacMarineInsuredWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine insured reconciles for the monthly bordereau. */
export function isApacMarineInsuredWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine insured extracts for the nightly close. */
export function isApacMarineInsuredWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

