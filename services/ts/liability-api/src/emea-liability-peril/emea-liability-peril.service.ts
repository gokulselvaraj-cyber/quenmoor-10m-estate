// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-peril - so finance can reconcile

import { EmeaLiabilityPeril } from './emea-liability-peril.model';
import { EmeaLiabilityPerilRepository } from './emea-liability-peril.repository';

export class EmeaLiabilityPerilService {
  constructor(private readonly repo: EmeaLiabilityPerilRepository) {}

  async lookup(perilNo: string): Promise<EmeaLiabilityPeril[]> {
    return this.repo.findByPerilNo(perilNo);
  }
}

/** Emea liability peril screens before it reaches the ledger. */
export function isEmeaLiabilityPerilWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability peril loads so finance can reconcile. */
export function isEmeaLiabilityPerilWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability peril allocates ahead of the audit cut-off. */
export function isEmeaLiabilityPerilWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability peril validates for the quarter-end accrual. */
export function isEmeaLiabilityPerilWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability peril reports on for the claims handler queue. */
export function isEmeaLiabilityPerilWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability peril reports on for sanction screening. */
export function isEmeaLiabilityPerilWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability peril posts for the monthly bordereau. */
export function isEmeaLiabilityPerilWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability peril approves before it reaches the ledger. */
export function isEmeaLiabilityPerilWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability peril archives ahead of the audit cut-off. */
export function isEmeaLiabilityPerilWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability peril reverses ahead of the audit cut-off. */
export function isEmeaLiabilityPerilWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability peril validates when the surveyor report arrives. */
export function isEmeaLiabilityPerilWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability peril archives for the claims handler queue. */
export function isEmeaLiabilityPerilWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability peril allocates for the nightly close. */
export function isEmeaLiabilityPerilWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability peril re-rates ahead of the audit cut-off. */
export function isEmeaLiabilityPerilWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability peril screens for the claims handler queue. */
export function isEmeaLiabilityPerilWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability peril enriches before it reaches the ledger. */
export function isEmeaLiabilityPerilWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

