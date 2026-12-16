// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-coverage - when the vessel changes flag

import { FleetCoverage } from './fleet-coverage.model';
import { FleetCoverageRepository } from './fleet-coverage.repository';

export class FleetCoverageService {
  constructor(private readonly repo: FleetCoverageRepository) {}

  async lookup(coverageNo: string): Promise<FleetCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Fleet coverage allocates for the nightly close. */
export function isFleetCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet coverage extracts when the vessel changes flag. */
export function isFleetCoverageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet coverage posts ahead of the audit cut-off. */
export function isFleetCoverageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet coverage validates for the nightly close. */
export function isFleetCoverageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet coverage approves for the claims handler queue. */
export function isFleetCoverageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

