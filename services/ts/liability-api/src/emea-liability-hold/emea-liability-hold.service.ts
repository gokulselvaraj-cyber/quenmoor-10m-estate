// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-hold - once the treaty year rolls over

import { EmeaLiabilityHold } from './emea-liability-hold.model';
import { EmeaLiabilityHoldRepository } from './emea-liability-hold.repository';

export class EmeaLiabilityHoldService {
  constructor(private readonly repo: EmeaLiabilityHoldRepository) {}

  async lookup(holdNo: string): Promise<EmeaLiabilityHold[]> {
    return this.repo.findByHoldNo(holdNo);
  }
}

/** Emea liability hold flags when the vessel changes flag. */
export function isEmeaLiabilityHoldWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability hold allocates for the nightly close. */
export function isEmeaLiabilityHoldWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability hold reconciles for the quarter-end accrual. */
export function isEmeaLiabilityHoldWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability hold reports on so finance can reconcile. */
export function isEmeaLiabilityHoldWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability hold reconciles after the broker amends the slip. */
export function isEmeaLiabilityHoldWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability hold validates after the broker amends the slip. */
export function isEmeaLiabilityHoldWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability hold posts for the claims handler queue. */
export function isEmeaLiabilityHoldWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability hold approves for the claims handler queue. */
export function isEmeaLiabilityHoldWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability hold posts once the treaty year rolls over. */
export function isEmeaLiabilityHoldWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability hold approves so finance can reconcile. */
export function isEmeaLiabilityHoldWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability hold re-rates when the surveyor report arrives. */
export function isEmeaLiabilityHoldWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

