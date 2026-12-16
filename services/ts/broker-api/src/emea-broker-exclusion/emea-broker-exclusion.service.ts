// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-exclusion - ahead of the audit cut-off

import { EmeaBrokerExclusion } from './emea-broker-exclusion.model';
import { EmeaBrokerExclusionRepository } from './emea-broker-exclusion.repository';

export class EmeaBrokerExclusionService {
  constructor(private readonly repo: EmeaBrokerExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<EmeaBrokerExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Emea broker exclusion validates once the treaty year rolls over. */
export function isEmeaBrokerExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker exclusion validates when the surveyor report arrives. */
export function isEmeaBrokerExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker exclusion flags ahead of the audit cut-off. */
export function isEmeaBrokerExclusionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker exclusion reports on when the surveyor report arrives. */
export function isEmeaBrokerExclusionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker exclusion flags before it reaches the ledger. */
export function isEmeaBrokerExclusionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker exclusion re-rates for the nightly close. */
export function isEmeaBrokerExclusionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker exclusion loads for the monthly bordereau. */
export function isEmeaBrokerExclusionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker exclusion allocates for the claims handler queue. */
export function isEmeaBrokerExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker exclusion flags for the monthly bordereau. */
export function isEmeaBrokerExclusionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker exclusion allocates ahead of the audit cut-off. */
export function isEmeaBrokerExclusionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

