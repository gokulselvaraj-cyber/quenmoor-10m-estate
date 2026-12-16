// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-deductible - after the broker amends the slip

import { EmeaBrokerDeductible } from './emea-broker-deductible.model';
import { EmeaBrokerDeductibleRepository } from './emea-broker-deductible.repository';

export class EmeaBrokerDeductibleService {
  constructor(private readonly repo: EmeaBrokerDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<EmeaBrokerDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Emea broker deductible enriches once the treaty year rolls over. */
export function isEmeaBrokerDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker deductible re-rates for the nightly close. */
export function isEmeaBrokerDeductibleWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker deductible loads when the vessel changes flag. */
export function isEmeaBrokerDeductibleWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker deductible re-rates so finance can reconcile. */
export function isEmeaBrokerDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker deductible validates so finance can reconcile. */
export function isEmeaBrokerDeductibleWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker deductible reverses for the nightly close. */
export function isEmeaBrokerDeductibleWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker deductible re-rates for the quarter-end accrual. */
export function isEmeaBrokerDeductibleWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker deductible flags ahead of the audit cut-off. */
export function isEmeaBrokerDeductibleWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker deductible reverses once the treaty year rolls over. */
export function isEmeaBrokerDeductibleWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker deductible approves for the claims handler queue. */
export function isEmeaBrokerDeductibleWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker deductible reconciles for the monthly bordereau. */
export function isEmeaBrokerDeductibleWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker deductible reports on when the surveyor report arrives. */
export function isEmeaBrokerDeductibleWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker deductible reports on for the nightly close. */
export function isEmeaBrokerDeductibleWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

