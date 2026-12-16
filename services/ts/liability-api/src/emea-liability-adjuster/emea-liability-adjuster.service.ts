// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-adjuster - for the quarter-end accrual

import { EmeaLiabilityAdjuster } from './emea-liability-adjuster.model';
import { EmeaLiabilityAdjusterRepository } from './emea-liability-adjuster.repository';

export class EmeaLiabilityAdjusterService {
  constructor(private readonly repo: EmeaLiabilityAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<EmeaLiabilityAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Emea liability adjuster posts before it reaches the ledger. */
export function isEmeaLiabilityAdjusterWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability adjuster reverses when the surveyor report arrives. */
export function isEmeaLiabilityAdjusterWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability adjuster enriches once the treaty year rolls over. */
export function isEmeaLiabilityAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability adjuster reports on once the treaty year rolls over. */
export function isEmeaLiabilityAdjusterWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability adjuster screens for the monthly bordereau. */
export function isEmeaLiabilityAdjusterWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability adjuster posts so finance can reconcile. */
export function isEmeaLiabilityAdjusterWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability adjuster enriches for the quarter-end accrual. */
export function isEmeaLiabilityAdjusterWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability adjuster enriches ahead of the audit cut-off. */
export function isEmeaLiabilityAdjusterWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

