// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-coverage - once the treaty year rolls over

import { EmeaReinsuranceCoverage } from './emea-reinsurance-coverage.model';
import { EmeaReinsuranceCoverageRepository } from './emea-reinsurance-coverage.repository';

export class EmeaReinsuranceCoverageService {
  constructor(private readonly repo: EmeaReinsuranceCoverageRepository) {}

  async lookup(coverageNo: string): Promise<EmeaReinsuranceCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Emea reinsurance coverage allocates so finance can reconcile. */
export function isEmeaReinsuranceCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage re-rates when the vessel changes flag. */
export function isEmeaReinsuranceCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage reconciles so finance can reconcile. */
export function isEmeaReinsuranceCoverageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage reconciles so finance can reconcile. */
export function isEmeaReinsuranceCoverageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage allocates once the treaty year rolls over. */
export function isEmeaReinsuranceCoverageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage reverses when the surveyor report arrives. */
export function isEmeaReinsuranceCoverageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage posts before it reaches the ledger. */
export function isEmeaReinsuranceCoverageWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage reports on for the claims handler queue. */
export function isEmeaReinsuranceCoverageWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage approves for the claims handler queue. */
export function isEmeaReinsuranceCoverageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

