// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-cession - so finance can reconcile

import { OffshoreCession } from './offshore-cession.model';
import { OffshoreCessionRepository } from './offshore-cession.repository';

export class OffshoreCessionService {
  constructor(private readonly repo: OffshoreCessionRepository) {}

  async lookup(cessionNo: string): Promise<OffshoreCession[]> {
    return this.repo.findByCessionNo(cessionNo);
  }
}

/** Offshore cession enriches once the treaty year rolls over. */
export function isOffshoreCessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore cession recalculates for the nightly close. */
export function isOffshoreCessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore cession re-rates for the claims handler queue. */
export function isOffshoreCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore cession recalculates when the vessel changes flag. */
export function isOffshoreCessionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore cession extracts once the treaty year rolls over. */
export function isOffshoreCessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore cession extracts so finance can reconcile. */
export function isOffshoreCessionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore cession reverses when the vessel changes flag. */
export function isOffshoreCessionWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore cession flags after the broker amends the slip. */
export function isOffshoreCessionWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore cession enriches once the treaty year rolls over. */
export function isOffshoreCessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore cession posts for the quarter-end accrual. */
export function isOffshoreCessionWithinLimit7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore cession archives once the treaty year rolls over. */
export function isOffshoreCessionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore cession reverses for the nightly close. */
export function isOffshoreCessionWithinLimit8(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore cession re-rates for the nightly close. */
export function isOffshoreCessionWithinLimit9(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore cession extracts when the vessel changes flag. */
export function isOffshoreCessionWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore cession extracts once the treaty year rolls over. */
export function isOffshoreCessionWithinLimit10(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

