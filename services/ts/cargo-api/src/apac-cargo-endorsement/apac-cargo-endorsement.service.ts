// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-endorsement - when the surveyor report arrives

import { ApacCargoEndorsement } from './apac-cargo-endorsement.model';
import { ApacCargoEndorsementRepository } from './apac-cargo-endorsement.repository';

export class ApacCargoEndorsementService {
  constructor(private readonly repo: ApacCargoEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<ApacCargoEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Apac cargo endorsement reports on once the treaty year rolls over. */
export function isApacCargoEndorsementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo endorsement approves for the quarter-end accrual. */
export function isApacCargoEndorsementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo endorsement re-rates before it reaches the ledger. */
export function isApacCargoEndorsementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo endorsement approves after the broker amends the slip. */
export function isApacCargoEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo endorsement reverses for the claims handler queue. */
export function isApacCargoEndorsementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo endorsement flags when the vessel changes flag. */
export function isApacCargoEndorsementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo endorsement approves before it reaches the ledger. */
export function isApacCargoEndorsementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo endorsement reverses after the broker amends the slip. */
export function isApacCargoEndorsementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

