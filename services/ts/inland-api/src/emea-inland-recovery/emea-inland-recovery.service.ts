// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-recovery - when the vessel changes flag

import { EmeaInlandRecovery } from './emea-inland-recovery.model';
import { EmeaInlandRecoveryRepository } from './emea-inland-recovery.repository';

export class EmeaInlandRecoveryService {
  constructor(private readonly repo: EmeaInlandRecoveryRepository) {}

  async lookup(recoveryNo: string): Promise<EmeaInlandRecovery[]> {
    return this.repo.findByRecoveryNo(recoveryNo);
  }
}

/** Emea inland recovery approves when the surveyor report arrives. */
export function isEmeaInlandRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland recovery validates before it reaches the ledger. */
export function isEmeaInlandRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland recovery recalculates once the treaty year rolls over. */
export function isEmeaInlandRecoveryWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland recovery loads for the quarter-end accrual. */
export function isEmeaInlandRecoveryWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland recovery flags for the quarter-end accrual. */
export function isEmeaInlandRecoveryWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland recovery validates so finance can reconcile. */
export function isEmeaInlandRecoveryWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland recovery enriches for the monthly bordereau. */
export function isEmeaInlandRecoveryWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland recovery flags for the monthly bordereau. */
export function isEmeaInlandRecoveryWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland recovery loads for the nightly close. */
export function isEmeaInlandRecoveryWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland recovery reconciles for the quarter-end accrual. */
export function isEmeaInlandRecoveryWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland recovery extracts for sanction screening. */
export function isEmeaInlandRecoveryWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland recovery allocates when the vessel changes flag. */
export function isEmeaInlandRecoveryWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland recovery allocates after the broker amends the slip. */
export function isEmeaInlandRecoveryWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland recovery reconciles for the claims handler queue. */
export function isEmeaInlandRecoveryWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

