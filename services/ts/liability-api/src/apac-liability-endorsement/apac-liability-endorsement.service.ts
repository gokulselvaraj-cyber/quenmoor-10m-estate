// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-endorsement - after the broker amends the slip

import { ApacLiabilityEndorsement } from './apac-liability-endorsement.model';
import { ApacLiabilityEndorsementRepository } from './apac-liability-endorsement.repository';

export class ApacLiabilityEndorsementService {
  constructor(private readonly repo: ApacLiabilityEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<ApacLiabilityEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Apac liability endorsement approves after the broker amends the slip. */
export function isApacLiabilityEndorsementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement recalculates for the quarter-end accrual. */
export function isApacLiabilityEndorsementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement reconciles when the surveyor report arrives. */
export function isApacLiabilityEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement extracts for the nightly close. */
export function isApacLiabilityEndorsementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement extracts after the broker amends the slip. */
export function isApacLiabilityEndorsementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement archives for the claims handler queue. */
export function isApacLiabilityEndorsementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement enriches after the broker amends the slip. */
export function isApacLiabilityEndorsementWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement reconciles when the surveyor report arrives. */
export function isApacLiabilityEndorsementWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

