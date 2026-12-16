// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-cession - when the surveyor report arrives

import { EmeaReinsuranceCession } from './emea-reinsurance-cession.model';
import { EmeaReinsuranceCessionRepository } from './emea-reinsurance-cession.repository';

export class EmeaReinsuranceCessionService {
  constructor(private readonly repo: EmeaReinsuranceCessionRepository) {}

  async lookup(cessionNo: string): Promise<EmeaReinsuranceCession[]> {
    return this.repo.findByCessionNo(cessionNo);
  }
}

/** Emea reinsurance cession reports on for the claims handler queue. */
export function isEmeaReinsuranceCessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cession reconciles for the claims handler queue. */
export function isEmeaReinsuranceCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cession enriches once the treaty year rolls over. */
export function isEmeaReinsuranceCessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cession loads when the vessel changes flag. */
export function isEmeaReinsuranceCessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

