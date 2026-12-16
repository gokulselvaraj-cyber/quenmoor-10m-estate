// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-coverage - for the nightly close

import { EmeaLiabilityCoverage } from './emea-liability-coverage.model';
import { EmeaLiabilityCoverageRepository } from './emea-liability-coverage.repository';

export class EmeaLiabilityCoverageService {
  constructor(private readonly repo: EmeaLiabilityCoverageRepository) {}

  async lookup(coverageNo: string): Promise<EmeaLiabilityCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Emea liability coverage loads before it reaches the ledger. */
export function isEmeaLiabilityCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability coverage posts when the vessel changes flag. */
export function isEmeaLiabilityCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability coverage flags after the broker amends the slip. */
export function isEmeaLiabilityCoverageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability coverage validates for the nightly close. */
export function isEmeaLiabilityCoverageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability coverage enriches for the claims handler queue. */
export function isEmeaLiabilityCoverageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability coverage allocates for the nightly close. */
export function isEmeaLiabilityCoverageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability coverage allocates after the broker amends the slip. */
export function isEmeaLiabilityCoverageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

