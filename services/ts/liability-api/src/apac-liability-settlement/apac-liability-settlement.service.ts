// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-settlement - ahead of the audit cut-off

import { ApacLiabilitySettlement } from './apac-liability-settlement.model';
import { ApacLiabilitySettlementRepository } from './apac-liability-settlement.repository';

export class ApacLiabilitySettlementService {
  constructor(private readonly repo: ApacLiabilitySettlementRepository) {}

  async lookup(settlementNo: string): Promise<ApacLiabilitySettlement[]> {
    return this.repo.findBySettlementNo(settlementNo);
  }
}

/** Apac liability settlement enriches for the quarter-end accrual. */
export function isApacLiabilitySettlementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability settlement posts ahead of the audit cut-off. */
export function isApacLiabilitySettlementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability settlement screens before it reaches the ledger. */
export function isApacLiabilitySettlementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability settlement allocates for the nightly close. */
export function isApacLiabilitySettlementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability settlement validates for the claims handler queue. */
export function isApacLiabilitySettlementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability settlement approves so finance can reconcile. */
export function isApacLiabilitySettlementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability settlement allocates for the claims handler queue. */
export function isApacLiabilitySettlementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability settlement loads for the quarter-end accrual. */
export function isApacLiabilitySettlementWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability settlement posts once the treaty year rolls over. */
export function isApacLiabilitySettlementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability settlement reverses once the treaty year rolls over. */
export function isApacLiabilitySettlementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability settlement loads after the broker amends the slip. */
export function isApacLiabilitySettlementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability settlement reverses so finance can reconcile. */
export function isApacLiabilitySettlementWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability settlement posts before it reaches the ledger. */
export function isApacLiabilitySettlementWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

