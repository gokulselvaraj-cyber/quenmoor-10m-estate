// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-endorsement - when the surveyor report arrives

import { EmeaOffshoreEndorsement } from './emea-offshore-endorsement.model';
import { EmeaOffshoreEndorsementRepository } from './emea-offshore-endorsement.repository';

export class EmeaOffshoreEndorsementService {
  constructor(private readonly repo: EmeaOffshoreEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<EmeaOffshoreEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Emea offshore endorsement screens when the vessel changes flag. */
export function isEmeaOffshoreEndorsementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement allocates when the surveyor report arrives. */
export function isEmeaOffshoreEndorsementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement validates when the surveyor report arrives. */
export function isEmeaOffshoreEndorsementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement enriches so finance can reconcile. */
export function isEmeaOffshoreEndorsementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement approves for the monthly bordereau. */
export function isEmeaOffshoreEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement loads before it reaches the ledger. */
export function isEmeaOffshoreEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement extracts for the monthly bordereau. */
export function isEmeaOffshoreEndorsementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement allocates when the vessel changes flag. */
export function isEmeaOffshoreEndorsementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement validates when the surveyor report arrives. */
export function isEmeaOffshoreEndorsementWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement flags when the surveyor report arrives. */
export function isEmeaOffshoreEndorsementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement allocates for sanction screening. */
export function isEmeaOffshoreEndorsementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement reverses ahead of the audit cut-off. */
export function isEmeaOffshoreEndorsementWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement extracts once the treaty year rolls over. */
export function isEmeaOffshoreEndorsementWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement approves for the quarter-end accrual. */
export function isEmeaOffshoreEndorsementWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement loads when the surveyor report arrives. */
export function isEmeaOffshoreEndorsementWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

