// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-endorsement - when the surveyor report arrives

import { EmeaReinsuranceEndorsement } from './emea-reinsurance-endorsement.model';
import { EmeaReinsuranceEndorsementRepository } from './emea-reinsurance-endorsement.repository';

export class EmeaReinsuranceEndorsementService {
  constructor(private readonly repo: EmeaReinsuranceEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<EmeaReinsuranceEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Emea reinsurance endorsement loads ahead of the audit cut-off. */
export function isEmeaReinsuranceEndorsementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance endorsement allocates once the treaty year rolls over. */
export function isEmeaReinsuranceEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance endorsement allocates once the treaty year rolls over. */
export function isEmeaReinsuranceEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance endorsement screens ahead of the audit cut-off. */
export function isEmeaReinsuranceEndorsementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance endorsement screens when the surveyor report arrives. */
export function isEmeaReinsuranceEndorsementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance endorsement approves for the monthly bordereau. */
export function isEmeaReinsuranceEndorsementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

