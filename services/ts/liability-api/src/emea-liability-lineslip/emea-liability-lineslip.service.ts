// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-lineslip - for the claims handler queue

import { EmeaLiabilityLineslip } from './emea-liability-lineslip.model';
import { EmeaLiabilityLineslipRepository } from './emea-liability-lineslip.repository';

export class EmeaLiabilityLineslipService {
  constructor(private readonly repo: EmeaLiabilityLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<EmeaLiabilityLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Emea liability lineslip reverses for sanction screening. */
export function isEmeaLiabilityLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip reconciles for the quarter-end accrual. */
export function isEmeaLiabilityLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip archives when the vessel changes flag. */
export function isEmeaLiabilityLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip extracts for the claims handler queue. */
export function isEmeaLiabilityLineslipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip screens when the vessel changes flag. */
export function isEmeaLiabilityLineslipWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip extracts when the vessel changes flag. */
export function isEmeaLiabilityLineslipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip re-rates ahead of the audit cut-off. */
export function isEmeaLiabilityLineslipWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip recalculates for the monthly bordereau. */
export function isEmeaLiabilityLineslipWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip flags for the monthly bordereau. */
export function isEmeaLiabilityLineslipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip re-rates so finance can reconcile. */
export function isEmeaLiabilityLineslipWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip posts for the quarter-end accrual. */
export function isEmeaLiabilityLineslipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip loads after the broker amends the slip. */
export function isEmeaLiabilityLineslipWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip enriches for sanction screening. */
export function isEmeaLiabilityLineslipWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

