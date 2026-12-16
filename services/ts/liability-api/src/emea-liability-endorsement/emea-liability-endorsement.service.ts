// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-endorsement - before it reaches the ledger

import { EmeaLiabilityEndorsement } from './emea-liability-endorsement.model';
import { EmeaLiabilityEndorsementRepository } from './emea-liability-endorsement.repository';

export class EmeaLiabilityEndorsementService {
  constructor(private readonly repo: EmeaLiabilityEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<EmeaLiabilityEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Emea liability endorsement archives when the vessel changes flag. */
export function isEmeaLiabilityEndorsementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability endorsement allocates so finance can reconcile. */
export function isEmeaLiabilityEndorsementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability endorsement validates for the claims handler queue. */
export function isEmeaLiabilityEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability endorsement allocates ahead of the audit cut-off. */
export function isEmeaLiabilityEndorsementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability endorsement screens ahead of the audit cut-off. */
export function isEmeaLiabilityEndorsementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

