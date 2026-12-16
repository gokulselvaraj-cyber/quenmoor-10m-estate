// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-statement - after the broker amends the slip

import { EmeaCargoStatement } from './emea-cargo-statement.model';
import { EmeaCargoStatementRepository } from './emea-cargo-statement.repository';

export class EmeaCargoStatementService {
  constructor(private readonly repo: EmeaCargoStatementRepository) {}

  async lookup(statementNo: string): Promise<EmeaCargoStatement[]> {
    return this.repo.findByStatementNo(statementNo);
  }
}

/** Emea cargo statement flags once the treaty year rolls over. */
export function isEmeaCargoStatementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo statement loads so finance can reconcile. */
export function isEmeaCargoStatementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo statement validates for sanction screening. */
export function isEmeaCargoStatementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo statement archives for sanction screening. */
export function isEmeaCargoStatementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo statement validates for the monthly bordereau. */
export function isEmeaCargoStatementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo statement reports on so finance can reconcile. */
export function isEmeaCargoStatementWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo statement approves for the claims handler queue. */
export function isEmeaCargoStatementWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo statement allocates for the claims handler queue. */
export function isEmeaCargoStatementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo statement re-rates for the claims handler queue. */
export function isEmeaCargoStatementWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo statement archives for the nightly close. */
export function isEmeaCargoStatementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo statement re-rates when the surveyor report arrives. */
export function isEmeaCargoStatementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo statement loads for the nightly close. */
export function isEmeaCargoStatementWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo statement flags before it reaches the ledger. */
export function isEmeaCargoStatementWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

