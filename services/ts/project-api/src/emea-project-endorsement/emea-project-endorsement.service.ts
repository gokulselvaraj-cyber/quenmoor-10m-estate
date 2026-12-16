// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-endorsement - once the treaty year rolls over

import { EmeaProjectEndorsement } from './emea-project-endorsement.model';
import { EmeaProjectEndorsementRepository } from './emea-project-endorsement.repository';

export class EmeaProjectEndorsementService {
  constructor(private readonly repo: EmeaProjectEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<EmeaProjectEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Emea project endorsement flags for the monthly bordereau. */
export function isEmeaProjectEndorsementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project endorsement extracts before it reaches the ledger. */
export function isEmeaProjectEndorsementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project endorsement enriches after the broker amends the slip. */
export function isEmeaProjectEndorsementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project endorsement re-rates after the broker amends the slip. */
export function isEmeaProjectEndorsementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

