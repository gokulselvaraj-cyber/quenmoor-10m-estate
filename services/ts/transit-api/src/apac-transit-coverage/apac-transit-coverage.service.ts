// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-coverage - so finance can reconcile

import { ApacTransitCoverage } from './apac-transit-coverage.model';
import { ApacTransitCoverageRepository } from './apac-transit-coverage.repository';

export class ApacTransitCoverageService {
  constructor(private readonly repo: ApacTransitCoverageRepository) {}

  async lookup(coverageNo: string): Promise<ApacTransitCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Apac transit coverage allocates for the monthly bordereau. */
export function isApacTransitCoverageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit coverage reconciles before it reaches the ledger. */
export function isApacTransitCoverageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit coverage screens ahead of the audit cut-off. */
export function isApacTransitCoverageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit coverage posts so finance can reconcile. */
export function isApacTransitCoverageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit coverage posts ahead of the audit cut-off. */
export function isApacTransitCoverageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit coverage allocates when the surveyor report arrives. */
export function isApacTransitCoverageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

