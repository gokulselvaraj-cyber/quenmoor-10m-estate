// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-endorsement - once the treaty year rolls over

import { OffshoreEndorsement } from './offshore-endorsement.model';
import { OffshoreEndorsementRepository } from './offshore-endorsement.repository';

export class OffshoreEndorsementService {
  constructor(private readonly repo: OffshoreEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<OffshoreEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Offshore endorsement flags so finance can reconcile. */
export function isOffshoreEndorsementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore endorsement reconciles for sanction screening. */
export function isOffshoreEndorsementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore endorsement loads for the quarter-end accrual. */
export function isOffshoreEndorsementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore endorsement screens for the quarter-end accrual. */
export function isOffshoreEndorsementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore endorsement recalculates for the nightly close. */
export function isOffshoreEndorsementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore endorsement screens for the quarter-end accrual. */
export function isOffshoreEndorsementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore endorsement archives so finance can reconcile. */
export function isOffshoreEndorsementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore endorsement screens once the treaty year rolls over. */
export function isOffshoreEndorsementWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

