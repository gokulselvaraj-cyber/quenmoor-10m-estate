// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-endorsement - for the quarter-end accrual

import { EmeaInlandEndorsement } from './emea-inland-endorsement.model';
import { EmeaInlandEndorsementRepository } from './emea-inland-endorsement.repository';

export class EmeaInlandEndorsementService {
  constructor(private readonly repo: EmeaInlandEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<EmeaInlandEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Emea inland endorsement reports on for sanction screening. */
export function isEmeaInlandEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland endorsement enriches before it reaches the ledger. */
export function isEmeaInlandEndorsementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland endorsement reports on for sanction screening. */
export function isEmeaInlandEndorsementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland endorsement approves after the broker amends the slip. */
export function isEmeaInlandEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland endorsement flags when the surveyor report arrives. */
export function isEmeaInlandEndorsementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland endorsement extracts after the broker amends the slip. */
export function isEmeaInlandEndorsementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

