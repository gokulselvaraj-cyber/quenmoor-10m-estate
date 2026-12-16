// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-cession - ahead of the audit cut-off

import { EmeaOffshoreCession } from './emea-offshore-cession.model';
import { EmeaOffshoreCessionRepository } from './emea-offshore-cession.repository';

export class EmeaOffshoreCessionService {
  constructor(private readonly repo: EmeaOffshoreCessionRepository) {}

  async lookup(cessionNo: string): Promise<EmeaOffshoreCession[]> {
    return this.repo.findByCessionNo(cessionNo);
  }
}

/** Emea offshore cession archives when the surveyor report arrives. */
export function isEmeaOffshoreCessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore cession posts for the monthly bordereau. */
export function isEmeaOffshoreCessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore cession archives for the quarter-end accrual. */
export function isEmeaOffshoreCessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore cession flags for sanction screening. */
export function isEmeaOffshoreCessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore cession flags for the monthly bordereau. */
export function isEmeaOffshoreCessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore cession flags so finance can reconcile. */
export function isEmeaOffshoreCessionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore cession archives before it reaches the ledger. */
export function isEmeaOffshoreCessionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore cession reconciles for the claims handler queue. */
export function isEmeaOffshoreCessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore cession reconciles when the vessel changes flag. */
export function isEmeaOffshoreCessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore cession screens once the treaty year rolls over. */
export function isEmeaOffshoreCessionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore cession approves for the quarter-end accrual. */
export function isEmeaOffshoreCessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore cession reports on when the surveyor report arrives. */
export function isEmeaOffshoreCessionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore cession recalculates when the vessel changes flag. */
export function isEmeaOffshoreCessionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore cession extracts when the vessel changes flag. */
export function isEmeaOffshoreCessionWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore cession loads when the vessel changes flag. */
export function isEmeaOffshoreCessionWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

