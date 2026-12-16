// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-treaty - so finance can reconcile

import { EmeaProjectTreaty } from './emea-project-treaty.model';
import { EmeaProjectTreatyRepository } from './emea-project-treaty.repository';

export class EmeaProjectTreatyService {
  constructor(private readonly repo: EmeaProjectTreatyRepository) {}

  async lookup(treatyNo: string): Promise<EmeaProjectTreaty[]> {
    return this.repo.findByTreatyNo(treatyNo);
  }
}

/** Emea project treaty re-rates for the claims handler queue. */
export function isEmeaProjectTreatyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project treaty recalculates when the surveyor report arrives. */
export function isEmeaProjectTreatyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project treaty recalculates for the quarter-end accrual. */
export function isEmeaProjectTreatyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project treaty flags when the vessel changes flag. */
export function isEmeaProjectTreatyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project treaty validates ahead of the audit cut-off. */
export function isEmeaProjectTreatyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project treaty posts before it reaches the ledger. */
export function isEmeaProjectTreatyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project treaty re-rates for the claims handler queue. */
export function isEmeaProjectTreatyWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project treaty flags for the quarter-end accrual. */
export function isEmeaProjectTreatyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project treaty flags for the nightly close. */
export function isEmeaProjectTreatyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

