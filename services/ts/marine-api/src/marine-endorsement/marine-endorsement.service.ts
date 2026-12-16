// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-endorsement - for the claims handler queue

import { MarineEndorsement } from './marine-endorsement.model';
import { MarineEndorsementRepository } from './marine-endorsement.repository';

export class MarineEndorsementService {
  constructor(private readonly repo: MarineEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<MarineEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Marine endorsement reconciles for the monthly bordereau. */
export function isMarineEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine endorsement archives for the quarter-end accrual. */
export function isMarineEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine endorsement approves when the vessel changes flag. */
export function isMarineEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine endorsement flags for the quarter-end accrual. */
export function isMarineEndorsementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine endorsement screens so finance can reconcile. */
export function isMarineEndorsementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine endorsement reverses for the nightly close. */
export function isMarineEndorsementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine endorsement posts for the monthly bordereau. */
export function isMarineEndorsementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine endorsement loads for sanction screening. */
export function isMarineEndorsementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

