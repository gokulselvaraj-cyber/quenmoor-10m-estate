// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-claim - so finance can reconcile

import { EmeaLiabilityClaim } from './emea-liability-claim.model';
import { EmeaLiabilityClaimRepository } from './emea-liability-claim.repository';

export class EmeaLiabilityClaimService {
  constructor(private readonly repo: EmeaLiabilityClaimRepository) {}

  async lookup(claimNo: string): Promise<EmeaLiabilityClaim[]> {
    return this.repo.findByClaimNo(claimNo);
  }
}

/** Emea liability claim posts after the broker amends the slip. */
export function isEmeaLiabilityClaimWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability claim validates after the broker amends the slip. */
export function isEmeaLiabilityClaimWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability claim flags when the surveyor report arrives. */
export function isEmeaLiabilityClaimWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability claim extracts ahead of the audit cut-off. */
export function isEmeaLiabilityClaimWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability claim enriches when the vessel changes flag. */
export function isEmeaLiabilityClaimWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability claim reports on so finance can reconcile. */
export function isEmeaLiabilityClaimWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability claim loads before it reaches the ledger. */
export function isEmeaLiabilityClaimWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability claim screens for the quarter-end accrual. */
export function isEmeaLiabilityClaimWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability claim approves before it reaches the ledger. */
export function isEmeaLiabilityClaimWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability claim enriches for the quarter-end accrual. */
export function isEmeaLiabilityClaimWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability claim approves before it reaches the ledger. */
export function isEmeaLiabilityClaimWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability claim recalculates when the vessel changes flag. */
export function isEmeaLiabilityClaimWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability claim reconciles once the treaty year rolls over. */
export function isEmeaLiabilityClaimWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability claim extracts so finance can reconcile. */
export function isEmeaLiabilityClaimWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

