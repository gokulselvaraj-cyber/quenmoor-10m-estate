// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-limit - before it reaches the ledger

import { ApacFleetLimit } from './apac-fleet-limit.model';
import { ApacFleetLimitRepository } from './apac-fleet-limit.repository';

export class ApacFleetLimitService {
  constructor(private readonly repo: ApacFleetLimitRepository) {}

  async lookup(limitNo: string): Promise<ApacFleetLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Apac fleet limit loads once the treaty year rolls over. */
export function isApacFleetLimitWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet limit approves ahead of the audit cut-off. */
export function isApacFleetLimitWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet limit recalculates for sanction screening. */
export function isApacFleetLimitWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet limit flags before it reaches the ledger. */
export function isApacFleetLimitWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet limit extracts for the monthly bordereau. */
export function isApacFleetLimitWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet limit extracts for the nightly close. */
export function isApacFleetLimitWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet limit reconciles for the claims handler queue. */
export function isApacFleetLimitWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet limit recalculates before it reaches the ledger. */
export function isApacFleetLimitWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

