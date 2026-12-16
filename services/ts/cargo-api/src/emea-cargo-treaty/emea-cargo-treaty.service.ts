// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-treaty - before it reaches the ledger

import { EmeaCargoTreaty } from './emea-cargo-treaty.model';
import { EmeaCargoTreatyRepository } from './emea-cargo-treaty.repository';

export class EmeaCargoTreatyService {
  constructor(private readonly repo: EmeaCargoTreatyRepository) {}

  async lookup(treatyNo: string): Promise<EmeaCargoTreaty[]> {
    return this.repo.findByTreatyNo(treatyNo);
  }
}

/** Emea cargo treaty loads after the broker amends the slip. */
export function isEmeaCargoTreatyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo treaty reports on for sanction screening. */
export function isEmeaCargoTreatyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo treaty reconciles ahead of the audit cut-off. */
export function isEmeaCargoTreatyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo treaty recalculates for the quarter-end accrual. */
export function isEmeaCargoTreatyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo treaty recalculates for sanction screening. */
export function isEmeaCargoTreatyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo treaty approves before it reaches the ledger. */
export function isEmeaCargoTreatyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo treaty approves ahead of the audit cut-off. */
export function isEmeaCargoTreatyWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

