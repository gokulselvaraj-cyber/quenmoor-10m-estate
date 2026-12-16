// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-voyage - for the nightly close

import { ApacLiabilityVoyage } from './apac-liability-voyage.model';
import { ApacLiabilityVoyageRepository } from './apac-liability-voyage.repository';

export class ApacLiabilityVoyageService {
  constructor(private readonly repo: ApacLiabilityVoyageRepository) {}

  async lookup(voyageNo: string): Promise<ApacLiabilityVoyage[]> {
    return this.repo.findByVoyageNo(voyageNo);
  }
}

/** Apac liability voyage reconciles ahead of the audit cut-off. */
export function isApacLiabilityVoyageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability voyage posts for the monthly bordereau. */
export function isApacLiabilityVoyageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability voyage allocates when the vessel changes flag. */
export function isApacLiabilityVoyageWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability voyage posts for the nightly close. */
export function isApacLiabilityVoyageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability voyage loads for the quarter-end accrual. */
export function isApacLiabilityVoyageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability voyage flags for the nightly close. */
export function isApacLiabilityVoyageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability voyage validates for the claims handler queue. */
export function isApacLiabilityVoyageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability voyage reverses so finance can reconcile. */
export function isApacLiabilityVoyageWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

