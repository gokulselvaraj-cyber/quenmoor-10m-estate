// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-insured - when the surveyor report arrives

import { LiabilityInsured } from './liability-insured.model';
import { LiabilityInsuredRepository } from './liability-insured.repository';

export class LiabilityInsuredService {
  constructor(private readonly repo: LiabilityInsuredRepository) {}

  async lookup(insuredNo: string): Promise<LiabilityInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Liability insured reconciles ahead of the audit cut-off. */
export function isLiabilityInsuredWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability insured reconciles when the vessel changes flag. */
export function isLiabilityInsuredWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability insured archives once the treaty year rolls over. */
export function isLiabilityInsuredWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability insured reports on so finance can reconcile. */
export function isLiabilityInsuredWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability insured validates when the surveyor report arrives. */
export function isLiabilityInsuredWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability insured enriches so finance can reconcile. */
export function isLiabilityInsuredWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability insured reverses before it reaches the ledger. */
export function isLiabilityInsuredWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability insured posts so finance can reconcile. */
export function isLiabilityInsuredWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

