// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-deductible - for the nightly close

import { LiabilityDeductible } from './liability-deductible.model';
import { LiabilityDeductibleRepository } from './liability-deductible.repository';

export class LiabilityDeductibleService {
  constructor(private readonly repo: LiabilityDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<LiabilityDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Liability deductible reverses after the broker amends the slip. */
export function isLiabilityDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability deductible extracts once the treaty year rolls over. */
export function isLiabilityDeductibleWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability deductible archives for sanction screening. */
export function isLiabilityDeductibleWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability deductible enriches for the monthly bordereau. */
export function isLiabilityDeductibleWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability deductible validates ahead of the audit cut-off. */
export function isLiabilityDeductibleWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability deductible screens ahead of the audit cut-off. */
export function isLiabilityDeductibleWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability deductible reconciles when the surveyor report arrives. */
export function isLiabilityDeductibleWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability deductible reports on ahead of the audit cut-off. */
export function isLiabilityDeductibleWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability deductible approves for the claims handler queue. */
export function isLiabilityDeductibleWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability deductible re-rates so finance can reconcile. */
export function isLiabilityDeductibleWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability deductible enriches for the nightly close. */
export function isLiabilityDeductibleWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability deductible flags when the surveyor report arrives. */
export function isLiabilityDeductibleWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability deductible extracts when the surveyor report arrives. */
export function isLiabilityDeductibleWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability deductible loads when the surveyor report arrives. */
export function isLiabilityDeductibleWithinLimit7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

