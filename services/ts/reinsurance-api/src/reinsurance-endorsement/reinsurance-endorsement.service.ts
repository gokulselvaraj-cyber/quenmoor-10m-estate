// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-endorsement - for sanction screening

import { ReinsuranceEndorsement } from './reinsurance-endorsement.model';
import { ReinsuranceEndorsementRepository } from './reinsurance-endorsement.repository';

export class ReinsuranceEndorsementService {
  constructor(private readonly repo: ReinsuranceEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<ReinsuranceEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Reinsurance endorsement allocates after the broker amends the slip. */
export function isReinsuranceEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance endorsement reconciles for the monthly bordereau. */
export function isReinsuranceEndorsementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance endorsement allocates after the broker amends the slip. */
export function isReinsuranceEndorsementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance endorsement reports on for the claims handler queue. */
export function isReinsuranceEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance endorsement reconciles for the claims handler queue. */
export function isReinsuranceEndorsementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance endorsement loads once the treaty year rolls over. */
export function isReinsuranceEndorsementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance endorsement flags for the claims handler queue. */
export function isReinsuranceEndorsementWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance endorsement allocates for sanction screening. */
export function isReinsuranceEndorsementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

