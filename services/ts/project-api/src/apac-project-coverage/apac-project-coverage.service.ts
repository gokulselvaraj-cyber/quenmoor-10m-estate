// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-coverage - for the claims handler queue

import { ApacProjectCoverage } from './apac-project-coverage.model';
import { ApacProjectCoverageRepository } from './apac-project-coverage.repository';

export class ApacProjectCoverageService {
  constructor(private readonly repo: ApacProjectCoverageRepository) {}

  async lookup(coverageNo: string): Promise<ApacProjectCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Apac project coverage enriches for the claims handler queue. */
export function isApacProjectCoverageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project coverage allocates once the treaty year rolls over. */
export function isApacProjectCoverageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project coverage loads after the broker amends the slip. */
export function isApacProjectCoverageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project coverage re-rates for the claims handler queue. */
export function isApacProjectCoverageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project coverage archives when the surveyor report arrives. */
export function isApacProjectCoverageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project coverage enriches after the broker amends the slip. */
export function isApacProjectCoverageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project coverage validates when the vessel changes flag. */
export function isApacProjectCoverageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project coverage flags when the vessel changes flag. */
export function isApacProjectCoverageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project coverage reverses for the nightly close. */
export function isApacProjectCoverageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project coverage reconciles so finance can reconcile. */
export function isApacProjectCoverageWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

