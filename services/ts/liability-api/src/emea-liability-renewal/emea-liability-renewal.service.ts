// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-renewal - before it reaches the ledger

import { EmeaLiabilityRenewal } from './emea-liability-renewal.model';
import { EmeaLiabilityRenewalRepository } from './emea-liability-renewal.repository';

export class EmeaLiabilityRenewalService {
  constructor(private readonly repo: EmeaLiabilityRenewalRepository) {}

  async lookup(renewalNo: string): Promise<EmeaLiabilityRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Emea liability renewal recalculates for the nightly close. */
export function isEmeaLiabilityRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability renewal screens after the broker amends the slip. */
export function isEmeaLiabilityRenewalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability renewal flags for sanction screening. */
export function isEmeaLiabilityRenewalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability renewal flags when the surveyor report arrives. */
export function isEmeaLiabilityRenewalWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability renewal recalculates after the broker amends the slip. */
export function isEmeaLiabilityRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability renewal loads for sanction screening. */
export function isEmeaLiabilityRenewalWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability renewal approves after the broker amends the slip. */
export function isEmeaLiabilityRenewalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability renewal extracts once the treaty year rolls over. */
export function isEmeaLiabilityRenewalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability renewal enriches for the quarter-end accrual. */
export function isEmeaLiabilityRenewalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability renewal flags for the quarter-end accrual. */
export function isEmeaLiabilityRenewalWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

