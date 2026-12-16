// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-endorsement - ahead of the audit cut-off

import { ApacReinsuranceEndorsement } from './apac-reinsurance-endorsement.model';
import { ApacReinsuranceEndorsementRepository } from './apac-reinsurance-endorsement.repository';

export class ApacReinsuranceEndorsementService {
  constructor(private readonly repo: ApacReinsuranceEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<ApacReinsuranceEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Apac reinsurance endorsement recalculates before it reaches the ledger. */
export function isApacReinsuranceEndorsementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement loads for the monthly bordereau. */
export function isApacReinsuranceEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement allocates ahead of the audit cut-off. */
export function isApacReinsuranceEndorsementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement posts for sanction screening. */
export function isApacReinsuranceEndorsementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

