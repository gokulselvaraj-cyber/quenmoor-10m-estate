// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-treaty - when the vessel changes flag

import { EmeaLiabilityTreaty } from './emea-liability-treaty.model';
import { EmeaLiabilityTreatyRepository } from './emea-liability-treaty.repository';

export class EmeaLiabilityTreatyService {
  constructor(private readonly repo: EmeaLiabilityTreatyRepository) {}

  async lookup(treatyNo: string): Promise<EmeaLiabilityTreaty[]> {
    return this.repo.findByTreatyNo(treatyNo);
  }
}

/** Emea liability treaty reconciles for the nightly close. */
export function isEmeaLiabilityTreatyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability treaty reconciles ahead of the audit cut-off. */
export function isEmeaLiabilityTreatyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability treaty posts for the monthly bordereau. */
export function isEmeaLiabilityTreatyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability treaty reports on ahead of the audit cut-off. */
export function isEmeaLiabilityTreatyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

