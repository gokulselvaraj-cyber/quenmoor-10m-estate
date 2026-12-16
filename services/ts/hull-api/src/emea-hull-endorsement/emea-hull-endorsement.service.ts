// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-endorsement - before it reaches the ledger

import { EmeaHullEndorsement } from './emea-hull-endorsement.model';
import { EmeaHullEndorsementRepository } from './emea-hull-endorsement.repository';

export class EmeaHullEndorsementService {
  constructor(private readonly repo: EmeaHullEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<EmeaHullEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Emea hull endorsement loads once the treaty year rolls over. */
export function isEmeaHullEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement enriches for sanction screening. */
export function isEmeaHullEndorsementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement extracts so finance can reconcile. */
export function isEmeaHullEndorsementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement re-rates once the treaty year rolls over. */
export function isEmeaHullEndorsementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement flags when the vessel changes flag. */
export function isEmeaHullEndorsementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement flags when the vessel changes flag. */
export function isEmeaHullEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement screens before it reaches the ledger. */
export function isEmeaHullEndorsementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement enriches for sanction screening. */
export function isEmeaHullEndorsementWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement recalculates when the surveyor report arrives. */
export function isEmeaHullEndorsementWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement extracts for the quarter-end accrual. */
export function isEmeaHullEndorsementWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement loads for the nightly close. */
export function isEmeaHullEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement enriches for the nightly close. */
export function isEmeaHullEndorsementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

