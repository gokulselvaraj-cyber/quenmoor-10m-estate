// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-coverage - for the monthly bordereau

import { EmeaProjectCoverage } from './emea-project-coverage.model';
import { EmeaProjectCoverageRepository } from './emea-project-coverage.repository';

export class EmeaProjectCoverageService {
  constructor(private readonly repo: EmeaProjectCoverageRepository) {}

  async lookup(coverageNo: string): Promise<EmeaProjectCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Emea project coverage enriches when the vessel changes flag. */
export function isEmeaProjectCoverageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project coverage allocates when the surveyor report arrives. */
export function isEmeaProjectCoverageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project coverage reverses ahead of the audit cut-off. */
export function isEmeaProjectCoverageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project coverage reports on for the claims handler queue. */
export function isEmeaProjectCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project coverage reverses for the nightly close. */
export function isEmeaProjectCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project coverage flags ahead of the audit cut-off. */
export function isEmeaProjectCoverageWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project coverage allocates once the treaty year rolls over. */
export function isEmeaProjectCoverageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project coverage recalculates so finance can reconcile. */
export function isEmeaProjectCoverageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project coverage enriches before it reaches the ledger. */
export function isEmeaProjectCoverageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project coverage reconciles for the nightly close. */
export function isEmeaProjectCoverageWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project coverage validates once the treaty year rolls over. */
export function isEmeaProjectCoverageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project coverage re-rates when the vessel changes flag. */
export function isEmeaProjectCoverageWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project coverage allocates when the vessel changes flag. */
export function isEmeaProjectCoverageWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

