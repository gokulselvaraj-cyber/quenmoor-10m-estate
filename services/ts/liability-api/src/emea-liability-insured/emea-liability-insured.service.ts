// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-insured - for the claims handler queue

import { EmeaLiabilityInsured } from './emea-liability-insured.model';
import { EmeaLiabilityInsuredRepository } from './emea-liability-insured.repository';

export class EmeaLiabilityInsuredService {
  constructor(private readonly repo: EmeaLiabilityInsuredRepository) {}

  async lookup(insuredNo: string): Promise<EmeaLiabilityInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Emea liability insured approves once the treaty year rolls over. */
export function isEmeaLiabilityInsuredWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability insured screens ahead of the audit cut-off. */
export function isEmeaLiabilityInsuredWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability insured re-rates for the monthly bordereau. */
export function isEmeaLiabilityInsuredWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability insured recalculates for the quarter-end accrual. */
export function isEmeaLiabilityInsuredWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability insured archives ahead of the audit cut-off. */
export function isEmeaLiabilityInsuredWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability insured reconciles so finance can reconcile. */
export function isEmeaLiabilityInsuredWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability insured allocates so finance can reconcile. */
export function isEmeaLiabilityInsuredWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability insured validates before it reaches the ledger. */
export function isEmeaLiabilityInsuredWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability insured allocates for the claims handler queue. */
export function isEmeaLiabilityInsuredWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability insured reverses for the claims handler queue. */
export function isEmeaLiabilityInsuredWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability insured extracts after the broker amends the slip. */
export function isEmeaLiabilityInsuredWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability insured allocates after the broker amends the slip. */
export function isEmeaLiabilityInsuredWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

