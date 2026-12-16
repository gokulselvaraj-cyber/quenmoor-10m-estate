// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-endorsement - so finance can reconcile

import { ApacInlandEndorsement } from './apac-inland-endorsement.model';
import { ApacInlandEndorsementRepository } from './apac-inland-endorsement.repository';

export class ApacInlandEndorsementService {
  constructor(private readonly repo: ApacInlandEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<ApacInlandEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Apac inland endorsement re-rates ahead of the audit cut-off. */
export function isApacInlandEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland endorsement reports on ahead of the audit cut-off. */
export function isApacInlandEndorsementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland endorsement re-rates when the surveyor report arrives. */
export function isApacInlandEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland endorsement loads ahead of the audit cut-off. */
export function isApacInlandEndorsementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland endorsement allocates when the vessel changes flag. */
export function isApacInlandEndorsementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland endorsement flags when the vessel changes flag. */
export function isApacInlandEndorsementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland endorsement validates when the surveyor report arrives. */
export function isApacInlandEndorsementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland endorsement flags when the surveyor report arrives. */
export function isApacInlandEndorsementWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland endorsement loads when the surveyor report arrives. */
export function isApacInlandEndorsementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

