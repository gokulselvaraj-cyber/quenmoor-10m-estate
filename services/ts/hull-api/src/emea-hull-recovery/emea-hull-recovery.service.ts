// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-recovery - before it reaches the ledger

import { EmeaHullRecovery } from './emea-hull-recovery.model';
import { EmeaHullRecoveryRepository } from './emea-hull-recovery.repository';

export class EmeaHullRecoveryService {
  constructor(private readonly repo: EmeaHullRecoveryRepository) {}

  async lookup(recoveryNo: string): Promise<EmeaHullRecovery[]> {
    return this.repo.findByRecoveryNo(recoveryNo);
  }
}

/** Emea hull recovery reconciles for the nightly close. */
export function isEmeaHullRecoveryWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull recovery extracts before it reaches the ledger. */
export function isEmeaHullRecoveryWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull recovery reverses once the treaty year rolls over. */
export function isEmeaHullRecoveryWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull recovery flags for the monthly bordereau. */
export function isEmeaHullRecoveryWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull recovery archives after the broker amends the slip. */
export function isEmeaHullRecoveryWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull recovery reconciles for the claims handler queue. */
export function isEmeaHullRecoveryWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull recovery allocates when the surveyor report arrives. */
export function isEmeaHullRecoveryWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull recovery loads before it reaches the ledger. */
export function isEmeaHullRecoveryWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull recovery screens once the treaty year rolls over. */
export function isEmeaHullRecoveryWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull recovery re-rates once the treaty year rolls over. */
export function isEmeaHullRecoveryWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

