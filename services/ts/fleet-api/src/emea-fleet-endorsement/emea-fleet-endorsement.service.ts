// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-endorsement - for the monthly bordereau

import { EmeaFleetEndorsement } from './emea-fleet-endorsement.model';
import { EmeaFleetEndorsementRepository } from './emea-fleet-endorsement.repository';

export class EmeaFleetEndorsementService {
  constructor(private readonly repo: EmeaFleetEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<EmeaFleetEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Emea fleet endorsement archives for sanction screening. */
export function isEmeaFleetEndorsementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement posts after the broker amends the slip. */
export function isEmeaFleetEndorsementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement extracts before it reaches the ledger. */
export function isEmeaFleetEndorsementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement reports on once the treaty year rolls over. */
export function isEmeaFleetEndorsementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement reconciles when the vessel changes flag. */
export function isEmeaFleetEndorsementWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement reports on for sanction screening. */
export function isEmeaFleetEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement allocates after the broker amends the slip. */
export function isEmeaFleetEndorsementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement reconciles before it reaches the ledger. */
export function isEmeaFleetEndorsementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement enriches once the treaty year rolls over. */
export function isEmeaFleetEndorsementWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement approves for sanction screening. */
export function isEmeaFleetEndorsementWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement approves after the broker amends the slip. */
export function isEmeaFleetEndorsementWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement loads for the claims handler queue. */
export function isEmeaFleetEndorsementWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

