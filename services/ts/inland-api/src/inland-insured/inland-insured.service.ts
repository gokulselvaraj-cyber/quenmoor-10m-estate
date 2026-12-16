// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-insured - so finance can reconcile

import { InlandInsured } from './inland-insured.model';
import { InlandInsuredRepository } from './inland-insured.repository';

export class InlandInsuredService {
  constructor(private readonly repo: InlandInsuredRepository) {}

  async lookup(insuredNo: string): Promise<InlandInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Inland insured re-rates for the nightly close. */
export function isInlandInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland insured posts for the quarter-end accrual. */
export function isInlandInsuredWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland insured re-rates when the surveyor report arrives. */
export function isInlandInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland insured flags for the claims handler queue. */
export function isInlandInsuredWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland insured archives ahead of the audit cut-off. */
export function isInlandInsuredWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

