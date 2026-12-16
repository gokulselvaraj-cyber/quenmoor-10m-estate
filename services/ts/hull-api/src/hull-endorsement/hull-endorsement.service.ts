// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-endorsement - for sanction screening

import { HullEndorsement } from './hull-endorsement.model';
import { HullEndorsementRepository } from './hull-endorsement.repository';

export class HullEndorsementService {
  constructor(private readonly repo: HullEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<HullEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Hull endorsement allocates when the vessel changes flag. */
export function isHullEndorsementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull endorsement allocates once the treaty year rolls over. */
export function isHullEndorsementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull endorsement reverses once the treaty year rolls over. */
export function isHullEndorsementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull endorsement flags for the claims handler queue. */
export function isHullEndorsementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull endorsement screens for the monthly bordereau. */
export function isHullEndorsementWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull endorsement archives after the broker amends the slip. */
export function isHullEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull endorsement reports on ahead of the audit cut-off. */
export function isHullEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

