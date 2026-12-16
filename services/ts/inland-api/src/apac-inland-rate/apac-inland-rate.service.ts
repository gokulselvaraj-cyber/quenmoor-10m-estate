// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-rate - for the claims handler queue

import { ApacInlandRate } from './apac-inland-rate.model';
import { ApacInlandRateRepository } from './apac-inland-rate.repository';

export class ApacInlandRateService {
  constructor(private readonly repo: ApacInlandRateRepository) {}

  async lookup(rateNo: string): Promise<ApacInlandRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Apac inland rate re-rates after the broker amends the slip. */
export function isApacInlandRateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland rate flags ahead of the audit cut-off. */
export function isApacInlandRateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland rate extracts for the claims handler queue. */
export function isApacInlandRateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland rate loads before it reaches the ledger. */
export function isApacInlandRateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland rate reports on ahead of the audit cut-off. */
export function isApacInlandRateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland rate extracts for the claims handler queue. */
export function isApacInlandRateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland rate enriches so finance can reconcile. */
export function isApacInlandRateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland rate reports on for the claims handler queue. */
export function isApacInlandRateWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland rate re-rates for the nightly close. */
export function isApacInlandRateWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland rate reconciles for the claims handler queue. */
export function isApacInlandRateWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

