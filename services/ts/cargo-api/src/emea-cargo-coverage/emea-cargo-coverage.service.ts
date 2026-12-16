// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-coverage - for the quarter-end accrual

import { EmeaCargoCoverage } from './emea-cargo-coverage.model';
import { EmeaCargoCoverageRepository } from './emea-cargo-coverage.repository';

export class EmeaCargoCoverageService {
  constructor(private readonly repo: EmeaCargoCoverageRepository) {}

  async lookup(coverageNo: string): Promise<EmeaCargoCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Emea cargo coverage allocates for the claims handler queue. */
export function isEmeaCargoCoverageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo coverage flags after the broker amends the slip. */
export function isEmeaCargoCoverageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo coverage screens ahead of the audit cut-off. */
export function isEmeaCargoCoverageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo coverage validates after the broker amends the slip. */
export function isEmeaCargoCoverageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo coverage extracts when the vessel changes flag. */
export function isEmeaCargoCoverageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo coverage archives after the broker amends the slip. */
export function isEmeaCargoCoverageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo coverage recalculates when the vessel changes flag. */
export function isEmeaCargoCoverageWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo coverage re-rates for the monthly bordereau. */
export function isEmeaCargoCoverageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo coverage flags for the claims handler queue. */
export function isEmeaCargoCoverageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

