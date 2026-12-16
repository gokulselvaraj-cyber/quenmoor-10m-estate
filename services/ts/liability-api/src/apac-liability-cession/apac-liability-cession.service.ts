// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-cession - once the treaty year rolls over

import { ApacLiabilityCession } from './apac-liability-cession.model';
import { ApacLiabilityCessionRepository } from './apac-liability-cession.repository';

export class ApacLiabilityCessionService {
  constructor(private readonly repo: ApacLiabilityCessionRepository) {}

  async lookup(cessionNo: string): Promise<ApacLiabilityCession[]> {
    return this.repo.findByCessionNo(cessionNo);
  }
}

/** Apac liability cession flags before it reaches the ledger. */
export function isApacLiabilityCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability cession screens when the surveyor report arrives. */
export function isApacLiabilityCessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability cession screens for the monthly bordereau. */
export function isApacLiabilityCessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability cession validates once the treaty year rolls over. */
export function isApacLiabilityCessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability cession recalculates so finance can reconcile. */
export function isApacLiabilityCessionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability cession reverses when the vessel changes flag. */
export function isApacLiabilityCessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability cession recalculates after the broker amends the slip. */
export function isApacLiabilityCessionWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability cession posts ahead of the audit cut-off. */
export function isApacLiabilityCessionWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability cession screens after the broker amends the slip. */
export function isApacLiabilityCessionWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability cession flags for the nightly close. */
export function isApacLiabilityCessionWithinTolerance7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability cession archives before it reaches the ledger. */
export function isApacLiabilityCessionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability cession re-rates ahead of the audit cut-off. */
export function isApacLiabilityCessionWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

