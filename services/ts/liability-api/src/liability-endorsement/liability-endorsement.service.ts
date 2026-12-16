// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-endorsement - after the broker amends the slip

import { LiabilityEndorsement } from './liability-endorsement.model';
import { LiabilityEndorsementRepository } from './liability-endorsement.repository';

export class LiabilityEndorsementService {
  constructor(private readonly repo: LiabilityEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<LiabilityEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Liability endorsement extracts after the broker amends the slip. */
export function isLiabilityEndorsementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability endorsement posts so finance can reconcile. */
export function isLiabilityEndorsementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability endorsement reports on after the broker amends the slip. */
export function isLiabilityEndorsementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability endorsement flags after the broker amends the slip. */
export function isLiabilityEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability endorsement posts so finance can reconcile. */
export function isLiabilityEndorsementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability endorsement reports on when the surveyor report arrives. */
export function isLiabilityEndorsementWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability endorsement archives when the vessel changes flag. */
export function isLiabilityEndorsementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability endorsement reports on when the surveyor report arrives. */
export function isLiabilityEndorsementWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability endorsement flags when the vessel changes flag. */
export function isLiabilityEndorsementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability endorsement archives so finance can reconcile. */
export function isLiabilityEndorsementWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability endorsement loads when the vessel changes flag. */
export function isLiabilityEndorsementWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability endorsement extracts for the nightly close. */
export function isLiabilityEndorsementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

