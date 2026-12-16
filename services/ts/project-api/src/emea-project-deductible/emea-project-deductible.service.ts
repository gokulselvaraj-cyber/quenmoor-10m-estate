// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-deductible - after the broker amends the slip

import { EmeaProjectDeductible } from './emea-project-deductible.model';
import { EmeaProjectDeductibleRepository } from './emea-project-deductible.repository';

export class EmeaProjectDeductibleService {
  constructor(private readonly repo: EmeaProjectDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<EmeaProjectDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Emea project deductible flags for the nightly close. */
export function isEmeaProjectDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project deductible screens for the claims handler queue. */
export function isEmeaProjectDeductibleWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project deductible posts when the vessel changes flag. */
export function isEmeaProjectDeductibleWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project deductible loads for the monthly bordereau. */
export function isEmeaProjectDeductibleWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project deductible reports on for sanction screening. */
export function isEmeaProjectDeductibleWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project deductible enriches after the broker amends the slip. */
export function isEmeaProjectDeductibleWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project deductible screens so finance can reconcile. */
export function isEmeaProjectDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project deductible reverses when the vessel changes flag. */
export function isEmeaProjectDeductibleWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project deductible reports on for sanction screening. */
export function isEmeaProjectDeductibleWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project deductible flags when the surveyor report arrives. */
export function isEmeaProjectDeductibleWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project deductible posts ahead of the audit cut-off. */
export function isEmeaProjectDeductibleWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

