// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-recovery - for the nightly close

import { EmeaLiabilityRecovery } from './emea-liability-recovery.model';
import { EmeaLiabilityRecoveryRepository } from './emea-liability-recovery.repository';

export class EmeaLiabilityRecoveryService {
  constructor(private readonly repo: EmeaLiabilityRecoveryRepository) {}

  async lookup(recoveryNo: string): Promise<EmeaLiabilityRecovery[]> {
    return this.repo.findByRecoveryNo(recoveryNo);
  }
}

/** Emea liability recovery loads when the vessel changes flag. */
export function isEmeaLiabilityRecoveryWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability recovery enriches for the monthly bordereau. */
export function isEmeaLiabilityRecoveryWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability recovery validates for the monthly bordereau. */
export function isEmeaLiabilityRecoveryWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability recovery validates for the monthly bordereau. */
export function isEmeaLiabilityRecoveryWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability recovery reports on after the broker amends the slip. */
export function isEmeaLiabilityRecoveryWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability recovery loads for the quarter-end accrual. */
export function isEmeaLiabilityRecoveryWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability recovery allocates after the broker amends the slip. */
export function isEmeaLiabilityRecoveryWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability recovery flags ahead of the audit cut-off. */
export function isEmeaLiabilityRecoveryWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability recovery extracts for the monthly bordereau. */
export function isEmeaLiabilityRecoveryWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability recovery reconciles once the treaty year rolls over. */
export function isEmeaLiabilityRecoveryWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability recovery screens after the broker amends the slip. */
export function isEmeaLiabilityRecoveryWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

