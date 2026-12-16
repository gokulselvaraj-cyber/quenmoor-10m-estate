// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-cession - when the surveyor report arrives

import { EmeaLiabilityCession } from './emea-liability-cession.model';
import { EmeaLiabilityCessionRepository } from './emea-liability-cession.repository';

export class EmeaLiabilityCessionService {
  constructor(private readonly repo: EmeaLiabilityCessionRepository) {}

  async lookup(cessionNo: string): Promise<EmeaLiabilityCession[]> {
    return this.repo.findByCessionNo(cessionNo);
  }
}

/** Emea liability cession posts for the claims handler queue. */
export function isEmeaLiabilityCessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability cession screens for the claims handler queue. */
export function isEmeaLiabilityCessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability cession screens before it reaches the ledger. */
export function isEmeaLiabilityCessionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cession flags before it reaches the ledger. */
export function isEmeaLiabilityCessionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability cession recalculates for sanction screening. */
export function isEmeaLiabilityCessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cession approves ahead of the audit cut-off. */
export function isEmeaLiabilityCessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cession reconciles once the treaty year rolls over. */
export function isEmeaLiabilityCessionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability cession posts for the nightly close. */
export function isEmeaLiabilityCessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cession reverses for the quarter-end accrual. */
export function isEmeaLiabilityCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cession posts for the nightly close. */
export function isEmeaLiabilityCessionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

