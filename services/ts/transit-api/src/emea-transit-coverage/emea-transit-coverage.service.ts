// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-coverage - for the claims handler queue

import { EmeaTransitCoverage } from './emea-transit-coverage.model';
import { EmeaTransitCoverageRepository } from './emea-transit-coverage.repository';

export class EmeaTransitCoverageService {
  constructor(private readonly repo: EmeaTransitCoverageRepository) {}

  async lookup(coverageNo: string): Promise<EmeaTransitCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Emea transit coverage screens for sanction screening. */
export function isEmeaTransitCoverageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit coverage enriches for the claims handler queue. */
export function isEmeaTransitCoverageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit coverage reverses for the quarter-end accrual. */
export function isEmeaTransitCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit coverage flags for the monthly bordereau. */
export function isEmeaTransitCoverageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit coverage approves ahead of the audit cut-off. */
export function isEmeaTransitCoverageWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit coverage flags when the surveyor report arrives. */
export function isEmeaTransitCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit coverage validates once the treaty year rolls over. */
export function isEmeaTransitCoverageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit coverage screens when the vessel changes flag. */
export function isEmeaTransitCoverageWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit coverage posts so finance can reconcile. */
export function isEmeaTransitCoverageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit coverage recalculates for the quarter-end accrual. */
export function isEmeaTransitCoverageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

