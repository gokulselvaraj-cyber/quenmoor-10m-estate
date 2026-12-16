// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-endorsement - when the surveyor report arrives

import { TransitEndorsement } from './transit-endorsement.model';
import { TransitEndorsementRepository } from './transit-endorsement.repository';

export class TransitEndorsementService {
  constructor(private readonly repo: TransitEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<TransitEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Transit endorsement posts ahead of the audit cut-off. */
export function isTransitEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit endorsement recalculates for the quarter-end accrual. */
export function isTransitEndorsementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit endorsement extracts before it reaches the ledger. */
export function isTransitEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit endorsement extracts for the monthly bordereau. */
export function isTransitEndorsementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit endorsement re-rates once the treaty year rolls over. */
export function isTransitEndorsementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit endorsement reverses so finance can reconcile. */
export function isTransitEndorsementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit endorsement recalculates once the treaty year rolls over. */
export function isTransitEndorsementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

