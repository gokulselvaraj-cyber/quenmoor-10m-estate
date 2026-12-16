// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-limit - for the claims handler queue

import { ReinsuranceLimit } from './reinsurance-limit.model';
import { ReinsuranceLimitRepository } from './reinsurance-limit.repository';

export class ReinsuranceLimitService {
  constructor(private readonly repo: ReinsuranceLimitRepository) {}

  async lookup(limitNo: string): Promise<ReinsuranceLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Reinsurance limit recalculates ahead of the audit cut-off. */
export function isReinsuranceLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance limit flags for the nightly close. */
export function isReinsuranceLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance limit allocates before it reaches the ledger. */
export function isReinsuranceLimitWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance limit archives for the quarter-end accrual. */
export function isReinsuranceLimitWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance limit archives for sanction screening. */
export function isReinsuranceLimitWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance limit approves when the surveyor report arrives. */
export function isReinsuranceLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance limit approves when the vessel changes flag. */
export function isReinsuranceLimitWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance limit re-rates once the treaty year rolls over. */
export function isReinsuranceLimitWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

