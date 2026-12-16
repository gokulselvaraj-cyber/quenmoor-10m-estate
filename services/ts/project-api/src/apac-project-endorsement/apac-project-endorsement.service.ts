// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-endorsement - for the monthly bordereau

import { ApacProjectEndorsement } from './apac-project-endorsement.model';
import { ApacProjectEndorsementRepository } from './apac-project-endorsement.repository';

export class ApacProjectEndorsementService {
  constructor(private readonly repo: ApacProjectEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<ApacProjectEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Apac project endorsement reports on when the vessel changes flag. */
export function isApacProjectEndorsementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project endorsement approves so finance can reconcile. */
export function isApacProjectEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project endorsement reports on when the surveyor report arrives. */
export function isApacProjectEndorsementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project endorsement extracts for sanction screening. */
export function isApacProjectEndorsementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project endorsement reconciles ahead of the audit cut-off. */
export function isApacProjectEndorsementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project endorsement archives before it reaches the ledger. */
export function isApacProjectEndorsementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project endorsement loads when the vessel changes flag. */
export function isApacProjectEndorsementWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project endorsement recalculates after the broker amends the slip. */
export function isApacProjectEndorsementWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project endorsement screens for the quarter-end accrual. */
export function isApacProjectEndorsementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

