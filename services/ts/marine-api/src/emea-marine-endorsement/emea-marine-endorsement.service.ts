// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-endorsement - for the quarter-end accrual

import { EmeaMarineEndorsement } from './emea-marine-endorsement.model';
import { EmeaMarineEndorsementRepository } from './emea-marine-endorsement.repository';

export class EmeaMarineEndorsementService {
  constructor(private readonly repo: EmeaMarineEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<EmeaMarineEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Emea marine endorsement posts when the surveyor report arrives. */
export function isEmeaMarineEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement approves for the claims handler queue. */
export function isEmeaMarineEndorsementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement reconciles ahead of the audit cut-off. */
export function isEmeaMarineEndorsementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement reports on for the quarter-end accrual. */
export function isEmeaMarineEndorsementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement reports on once the treaty year rolls over. */
export function isEmeaMarineEndorsementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement reverses for sanction screening. */
export function isEmeaMarineEndorsementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement screens for the quarter-end accrual. */
export function isEmeaMarineEndorsementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement flags before it reaches the ledger. */
export function isEmeaMarineEndorsementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement reports on for the quarter-end accrual. */
export function isEmeaMarineEndorsementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement validates for the claims handler queue. */
export function isEmeaMarineEndorsementWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement reports on for the nightly close. */
export function isEmeaMarineEndorsementWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

