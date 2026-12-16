// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-endorsement - for the monthly bordereau

import { ApacFleetEndorsement } from './apac-fleet-endorsement.model';
import { ApacFleetEndorsementRepository } from './apac-fleet-endorsement.repository';

export class ApacFleetEndorsementService {
  constructor(private readonly repo: ApacFleetEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<ApacFleetEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Apac fleet endorsement flags before it reaches the ledger. */
export function isApacFleetEndorsementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet endorsement extracts before it reaches the ledger. */
export function isApacFleetEndorsementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet endorsement extracts for the claims handler queue. */
export function isApacFleetEndorsementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet endorsement loads ahead of the audit cut-off. */
export function isApacFleetEndorsementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet endorsement reconciles for the claims handler queue. */
export function isApacFleetEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

