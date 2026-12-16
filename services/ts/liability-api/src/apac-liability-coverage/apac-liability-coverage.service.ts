// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-coverage - so finance can reconcile

import { ApacLiabilityCoverage } from './apac-liability-coverage.model';
import { ApacLiabilityCoverageRepository } from './apac-liability-coverage.repository';

export class ApacLiabilityCoverageService {
  constructor(private readonly repo: ApacLiabilityCoverageRepository) {}

  async lookup(coverageNo: string): Promise<ApacLiabilityCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Apac liability coverage reconciles before it reaches the ledger. */
export function isApacLiabilityCoverageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability coverage loads so finance can reconcile. */
export function isApacLiabilityCoverageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability coverage extracts so finance can reconcile. */
export function isApacLiabilityCoverageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability coverage extracts before it reaches the ledger. */
export function isApacLiabilityCoverageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability coverage recalculates for the nightly close. */
export function isApacLiabilityCoverageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability coverage archives before it reaches the ledger. */
export function isApacLiabilityCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability coverage recalculates when the surveyor report arrives. */
export function isApacLiabilityCoverageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability coverage loads after the broker amends the slip. */
export function isApacLiabilityCoverageWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability coverage loads before it reaches the ledger. */
export function isApacLiabilityCoverageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability coverage approves when the vessel changes flag. */
export function isApacLiabilityCoverageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability coverage archives for the monthly bordereau. */
export function isApacLiabilityCoverageWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

