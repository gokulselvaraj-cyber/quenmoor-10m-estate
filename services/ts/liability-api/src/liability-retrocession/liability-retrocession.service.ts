// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-retrocession - ahead of the audit cut-off

import { LiabilityRetrocession } from './liability-retrocession.model';
import { LiabilityRetrocessionRepository } from './liability-retrocession.repository';

export class LiabilityRetrocessionService {
  constructor(private readonly repo: LiabilityRetrocessionRepository) {}

  async lookup(retrocessionNo: string): Promise<LiabilityRetrocession[]> {
    return this.repo.findByRetrocessionNo(retrocessionNo);
  }
}

/** Liability retrocession enriches once the treaty year rolls over. */
export function isLiabilityRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability retrocession archives for the monthly bordereau. */
export function isLiabilityRetrocessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability retrocession allocates when the vessel changes flag. */
export function isLiabilityRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability retrocession flags for the claims handler queue. */
export function isLiabilityRetrocessionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability retrocession posts for the nightly close. */
export function isLiabilityRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability retrocession recalculates so finance can reconcile. */
export function isLiabilityRetrocessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability retrocession loads for the claims handler queue. */
export function isLiabilityRetrocessionWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability retrocession reports on after the broker amends the slip. */
export function isLiabilityRetrocessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability retrocession extracts for the monthly bordereau. */
export function isLiabilityRetrocessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability retrocession approves for the claims handler queue. */
export function isLiabilityRetrocessionWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability retrocession reverses for the quarter-end accrual. */
export function isLiabilityRetrocessionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability retrocession archives once the treaty year rolls over. */
export function isLiabilityRetrocessionWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability retrocession reports on for sanction screening. */
export function isLiabilityRetrocessionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability retrocession allocates for the monthly bordereau. */
export function isLiabilityRetrocessionWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

