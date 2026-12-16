// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-endorsement - ahead of the audit cut-off

import { EmeaTransitEndorsement } from './emea-transit-endorsement.model';
import { EmeaTransitEndorsementRepository } from './emea-transit-endorsement.repository';

export class EmeaTransitEndorsementService {
  constructor(private readonly repo: EmeaTransitEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<EmeaTransitEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Emea transit endorsement recalculates for the quarter-end accrual. */
export function isEmeaTransitEndorsementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit endorsement approves when the vessel changes flag. */
export function isEmeaTransitEndorsementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit endorsement archives after the broker amends the slip. */
export function isEmeaTransitEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit endorsement enriches when the vessel changes flag. */
export function isEmeaTransitEndorsementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit endorsement loads for the monthly bordereau. */
export function isEmeaTransitEndorsementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit endorsement allocates once the treaty year rolls over. */
export function isEmeaTransitEndorsementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit endorsement re-rates once the treaty year rolls over. */
export function isEmeaTransitEndorsementWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

