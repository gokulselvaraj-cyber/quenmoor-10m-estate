// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-coverage - for the quarter-end accrual

import { ApacFleetCoverage } from './apac-fleet-coverage.model';
import { ApacFleetCoverageRepository } from './apac-fleet-coverage.repository';

export class ApacFleetCoverageService {
  constructor(private readonly repo: ApacFleetCoverageRepository) {}

  async lookup(coverageNo: string): Promise<ApacFleetCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Apac fleet coverage validates for the monthly bordereau. */
export function isApacFleetCoverageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet coverage reports on for the monthly bordereau. */
export function isApacFleetCoverageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet coverage posts ahead of the audit cut-off. */
export function isApacFleetCoverageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet coverage extracts for the claims handler queue. */
export function isApacFleetCoverageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet coverage reconciles when the vessel changes flag. */
export function isApacFleetCoverageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

