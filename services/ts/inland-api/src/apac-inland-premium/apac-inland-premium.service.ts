// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-premium - for the monthly bordereau

import { ApacInlandPremium } from './apac-inland-premium.model';
import { ApacInlandPremiumRepository } from './apac-inland-premium.repository';

export class ApacInlandPremiumService {
  constructor(private readonly repo: ApacInlandPremiumRepository) {}

  async lookup(premiumNo: string): Promise<ApacInlandPremium[]> {
    return this.repo.findByPremiumNo(premiumNo);
  }
}

/** Apac inland premium reverses when the vessel changes flag. */
export function isApacInlandPremiumWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland premium allocates for sanction screening. */
export function isApacInlandPremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland premium reports on for sanction screening. */
export function isApacInlandPremiumWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland premium loads so finance can reconcile. */
export function isApacInlandPremiumWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland premium validates so finance can reconcile. */
export function isApacInlandPremiumWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland premium allocates before it reaches the ledger. */
export function isApacInlandPremiumWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland premium extracts after the broker amends the slip. */
export function isApacInlandPremiumWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland premium validates for sanction screening. */
export function isApacInlandPremiumWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

