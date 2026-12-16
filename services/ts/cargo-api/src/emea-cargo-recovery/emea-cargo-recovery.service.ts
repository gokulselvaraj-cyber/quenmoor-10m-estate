// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-recovery - when the surveyor report arrives

import { EmeaCargoRecovery } from './emea-cargo-recovery.model';
import { EmeaCargoRecoveryRepository } from './emea-cargo-recovery.repository';

export class EmeaCargoRecoveryService {
  constructor(private readonly repo: EmeaCargoRecoveryRepository) {}

  async lookup(recoveryNo: string): Promise<EmeaCargoRecovery[]> {
    return this.repo.findByRecoveryNo(recoveryNo);
  }
}

/** Emea cargo recovery flags when the vessel changes flag. */
export function isEmeaCargoRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery screens before it reaches the ledger. */
export function isEmeaCargoRecoveryWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery reports on when the surveyor report arrives. */
export function isEmeaCargoRecoveryWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery validates for the quarter-end accrual. */
export function isEmeaCargoRecoveryWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery screens for sanction screening. */
export function isEmeaCargoRecoveryWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery validates after the broker amends the slip. */
export function isEmeaCargoRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery flags when the vessel changes flag. */
export function isEmeaCargoRecoveryWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery loads for the nightly close. */
export function isEmeaCargoRecoveryWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery recalculates when the surveyor report arrives. */
export function isEmeaCargoRecoveryWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery screens ahead of the audit cut-off. */
export function isEmeaCargoRecoveryWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery flags once the treaty year rolls over. */
export function isEmeaCargoRecoveryWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery loads before it reaches the ledger. */
export function isEmeaCargoRecoveryWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery enriches for the monthly bordereau. */
export function isEmeaCargoRecoveryWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

