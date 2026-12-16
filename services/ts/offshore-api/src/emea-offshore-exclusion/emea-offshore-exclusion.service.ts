// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-exclusion - when the vessel changes flag

import { EmeaOffshoreExclusion } from './emea-offshore-exclusion.model';
import { EmeaOffshoreExclusionRepository } from './emea-offshore-exclusion.repository';

export class EmeaOffshoreExclusionService {
  constructor(private readonly repo: EmeaOffshoreExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<EmeaOffshoreExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Emea offshore exclusion flags when the surveyor report arrives. */
export function isEmeaOffshoreExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion enriches once the treaty year rolls over. */
export function isEmeaOffshoreExclusionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion approves when the vessel changes flag. */
export function isEmeaOffshoreExclusionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion screens ahead of the audit cut-off. */
export function isEmeaOffshoreExclusionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion recalculates so finance can reconcile. */
export function isEmeaOffshoreExclusionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion reports on before it reaches the ledger. */
export function isEmeaOffshoreExclusionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion loads after the broker amends the slip. */
export function isEmeaOffshoreExclusionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion validates for the claims handler queue. */
export function isEmeaOffshoreExclusionWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion reports on for the claims handler queue. */
export function isEmeaOffshoreExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion validates before it reaches the ledger. */
export function isEmeaOffshoreExclusionWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion screens before it reaches the ledger. */
export function isEmeaOffshoreExclusionWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion validates when the surveyor report arrives. */
export function isEmeaOffshoreExclusionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion posts for the claims handler queue. */
export function isEmeaOffshoreExclusionWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

