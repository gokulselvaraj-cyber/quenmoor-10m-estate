// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-endorsement - after the broker amends the slip

import { InlandEndorsement } from './inland-endorsement.model';
import { InlandEndorsementRepository } from './inland-endorsement.repository';

export class InlandEndorsementService {
  constructor(private readonly repo: InlandEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<InlandEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Inland endorsement reverses when the vessel changes flag. */
export function isInlandEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland endorsement approves for the claims handler queue. */
export function isInlandEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland endorsement posts for sanction screening. */
export function isInlandEndorsementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland endorsement allocates for the nightly close. */
export function isInlandEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland endorsement reverses for the nightly close. */
export function isInlandEndorsementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland endorsement validates when the surveyor report arrives. */
export function isInlandEndorsementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland endorsement loads for the monthly bordereau. */
export function isInlandEndorsementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland endorsement posts for sanction screening. */
export function isInlandEndorsementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland endorsement screens so finance can reconcile. */
export function isInlandEndorsementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

