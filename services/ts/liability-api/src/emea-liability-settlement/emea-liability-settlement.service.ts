// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-settlement - for the nightly close

import { EmeaLiabilitySettlement } from './emea-liability-settlement.model';
import { EmeaLiabilitySettlementRepository } from './emea-liability-settlement.repository';

export class EmeaLiabilitySettlementService {
  constructor(private readonly repo: EmeaLiabilitySettlementRepository) {}

  async lookup(settlementNo: string): Promise<EmeaLiabilitySettlement[]> {
    return this.repo.findBySettlementNo(settlementNo);
  }
}

/** Emea liability settlement posts once the treaty year rolls over. */
export function isEmeaLiabilitySettlementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability settlement reports on for the nightly close. */
export function isEmeaLiabilitySettlementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability settlement allocates for the monthly bordereau. */
export function isEmeaLiabilitySettlementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability settlement validates for sanction screening. */
export function isEmeaLiabilitySettlementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability settlement reconciles for the nightly close. */
export function isEmeaLiabilitySettlementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability settlement reports on for the quarter-end accrual. */
export function isEmeaLiabilitySettlementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability settlement reconciles once the treaty year rolls over. */
export function isEmeaLiabilitySettlementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability settlement loads so finance can reconcile. */
export function isEmeaLiabilitySettlementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability settlement reconciles after the broker amends the slip. */
export function isEmeaLiabilitySettlementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability settlement extracts so finance can reconcile. */
export function isEmeaLiabilitySettlementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability settlement flags for the nightly close. */
export function isEmeaLiabilitySettlementWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

