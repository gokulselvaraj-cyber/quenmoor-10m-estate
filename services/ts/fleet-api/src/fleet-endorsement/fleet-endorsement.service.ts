// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-endorsement - when the vessel changes flag

import { FleetEndorsement } from './fleet-endorsement.model';
import { FleetEndorsementRepository } from './fleet-endorsement.repository';

export class FleetEndorsementService {
  constructor(private readonly repo: FleetEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<FleetEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Fleet endorsement re-rates before it reaches the ledger. */
export function isFleetEndorsementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet endorsement approves after the broker amends the slip. */
export function isFleetEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet endorsement validates for the monthly bordereau. */
export function isFleetEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet endorsement extracts before it reaches the ledger. */
export function isFleetEndorsementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet endorsement reconciles for the quarter-end accrual. */
export function isFleetEndorsementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet endorsement extracts when the surveyor report arrives. */
export function isFleetEndorsementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet endorsement re-rates for the monthly bordereau. */
export function isFleetEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet endorsement reports on for sanction screening. */
export function isFleetEndorsementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet endorsement posts when the vessel changes flag. */
export function isFleetEndorsementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet endorsement extracts for the nightly close. */
export function isFleetEndorsementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet endorsement screens for the nightly close. */
export function isFleetEndorsementWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

