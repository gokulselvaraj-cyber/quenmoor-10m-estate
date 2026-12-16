// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-coverage - for the claims handler queue

import { EmeaFleetCoverage } from './emea-fleet-coverage.model';
import { EmeaFleetCoverageRepository } from './emea-fleet-coverage.repository';

export class EmeaFleetCoverageService {
  constructor(private readonly repo: EmeaFleetCoverageRepository) {}

  async lookup(coverageNo: string): Promise<EmeaFleetCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Emea fleet coverage recalculates for the nightly close. */
export function isEmeaFleetCoverageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet coverage flags when the surveyor report arrives. */
export function isEmeaFleetCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet coverage posts when the surveyor report arrives. */
export function isEmeaFleetCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet coverage reports on before it reaches the ledger. */
export function isEmeaFleetCoverageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet coverage archives before it reaches the ledger. */
export function isEmeaFleetCoverageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet coverage archives before it reaches the ledger. */
export function isEmeaFleetCoverageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

