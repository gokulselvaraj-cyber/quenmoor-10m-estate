// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-deductible - when the surveyor report arrives

import { EmeaLiabilityDeductible } from './emea-liability-deductible.model';
import { EmeaLiabilityDeductibleRepository } from './emea-liability-deductible.repository';

export class EmeaLiabilityDeductibleService {
  constructor(private readonly repo: EmeaLiabilityDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<EmeaLiabilityDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Emea liability deductible reverses before it reaches the ledger. */
export function isEmeaLiabilityDeductibleWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability deductible recalculates so finance can reconcile. */
export function isEmeaLiabilityDeductibleWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability deductible archives when the vessel changes flag. */
export function isEmeaLiabilityDeductibleWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability deductible reverses for the monthly bordereau. */
export function isEmeaLiabilityDeductibleWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability deductible enriches for the claims handler queue. */
export function isEmeaLiabilityDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability deductible re-rates so finance can reconcile. */
export function isEmeaLiabilityDeductibleWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability deductible recalculates after the broker amends the slip. */
export function isEmeaLiabilityDeductibleWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability deductible archives for the monthly bordereau. */
export function isEmeaLiabilityDeductibleWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability deductible validates for sanction screening. */
export function isEmeaLiabilityDeductibleWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

