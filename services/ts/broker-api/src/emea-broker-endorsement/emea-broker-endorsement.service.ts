// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-endorsement - for the claims handler queue

import { EmeaBrokerEndorsement } from './emea-broker-endorsement.model';
import { EmeaBrokerEndorsementRepository } from './emea-broker-endorsement.repository';

export class EmeaBrokerEndorsementService {
  constructor(private readonly repo: EmeaBrokerEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<EmeaBrokerEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Emea broker endorsement validates once the treaty year rolls over. */
export function isEmeaBrokerEndorsementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker endorsement screens when the surveyor report arrives. */
export function isEmeaBrokerEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker endorsement reverses when the vessel changes flag. */
export function isEmeaBrokerEndorsementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker endorsement enriches when the vessel changes flag. */
export function isEmeaBrokerEndorsementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

