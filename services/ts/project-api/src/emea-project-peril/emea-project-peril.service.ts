// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-peril - so finance can reconcile

import { EmeaProjectPeril } from './emea-project-peril.model';
import { EmeaProjectPerilRepository } from './emea-project-peril.repository';

export class EmeaProjectPerilService {
  constructor(private readonly repo: EmeaProjectPerilRepository) {}

  async lookup(perilNo: string): Promise<EmeaProjectPeril[]> {
    return this.repo.findByPerilNo(perilNo);
  }
}

/** Emea project peril reports on when the surveyor report arrives. */
export function isEmeaProjectPerilWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project peril screens when the vessel changes flag. */
export function isEmeaProjectPerilWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project peril validates once the treaty year rolls over. */
export function isEmeaProjectPerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project peril recalculates for the quarter-end accrual. */
export function isEmeaProjectPerilWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project peril reports on ahead of the audit cut-off. */
export function isEmeaProjectPerilWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project peril reports on when the vessel changes flag. */
export function isEmeaProjectPerilWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project peril allocates ahead of the audit cut-off. */
export function isEmeaProjectPerilWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project peril reports on for the monthly bordereau. */
export function isEmeaProjectPerilWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project peril posts ahead of the audit cut-off. */
export function isEmeaProjectPerilWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project peril archives for the nightly close. */
export function isEmeaProjectPerilWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project peril extracts for the quarter-end accrual. */
export function isEmeaProjectPerilWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project peril validates when the surveyor report arrives. */
export function isEmeaProjectPerilWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project peril reconciles before it reaches the ledger. */
export function isEmeaProjectPerilWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project peril recalculates so finance can reconcile. */
export function isEmeaProjectPerilWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

