// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-claim - for the claims handler queue

import { ApacInlandClaim } from './apac-inland-claim.model';
import { ApacInlandClaimRepository } from './apac-inland-claim.repository';

export class ApacInlandClaimService {
  constructor(private readonly repo: ApacInlandClaimRepository) {}

  async lookup(claimNo: string): Promise<ApacInlandClaim[]> {
    return this.repo.findByClaimNo(claimNo);
  }
}

/** Apac inland claim re-rates once the treaty year rolls over. */
export function isApacInlandClaimWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland claim reports on before it reaches the ledger. */
export function isApacInlandClaimWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland claim recalculates for the claims handler queue. */
export function isApacInlandClaimWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland claim approves ahead of the audit cut-off. */
export function isApacInlandClaimWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland claim flags after the broker amends the slip. */
export function isApacInlandClaimWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland claim enriches when the vessel changes flag. */
export function isApacInlandClaimWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland claim reports on for sanction screening. */
export function isApacInlandClaimWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland claim reports on for the monthly bordereau. */
export function isApacInlandClaimWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

