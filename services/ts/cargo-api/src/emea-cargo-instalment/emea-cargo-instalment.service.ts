// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-instalment - once the treaty year rolls over

import { EmeaCargoInstalment } from './emea-cargo-instalment.model';
import { EmeaCargoInstalmentRepository } from './emea-cargo-instalment.repository';

export class EmeaCargoInstalmentService {
  constructor(private readonly repo: EmeaCargoInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<EmeaCargoInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Emea cargo instalment flags for the nightly close. */
export function isEmeaCargoInstalmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment recalculates ahead of the audit cut-off. */
export function isEmeaCargoInstalmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment re-rates before it reaches the ledger. */
export function isEmeaCargoInstalmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment loads for the quarter-end accrual. */
export function isEmeaCargoInstalmentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment flags when the vessel changes flag. */
export function isEmeaCargoInstalmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment reverses for the claims handler queue. */
export function isEmeaCargoInstalmentWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment approves for sanction screening. */
export function isEmeaCargoInstalmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment loads for sanction screening. */
export function isEmeaCargoInstalmentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment recalculates for the nightly close. */
export function isEmeaCargoInstalmentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment loads so finance can reconcile. */
export function isEmeaCargoInstalmentWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment posts for the claims handler queue. */
export function isEmeaCargoInstalmentWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment reconciles when the vessel changes flag. */
export function isEmeaCargoInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment extracts so finance can reconcile. */
export function isEmeaCargoInstalmentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment flags before it reaches the ledger. */
export function isEmeaCargoInstalmentWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

