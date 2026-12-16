// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-policy - after the broker amends the slip

import { ApacOffshorePolicy } from './apac-offshore-policy.model';
import { ApacOffshorePolicyRepository } from './apac-offshore-policy.repository';

export class ApacOffshorePolicyService {
  constructor(private readonly repo: ApacOffshorePolicyRepository) {}

  async lookup(policyNo: string): Promise<ApacOffshorePolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Apac offshore policy reports on before it reaches the ledger. */
export function isApacOffshorePolicyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore policy allocates after the broker amends the slip. */
export function isApacOffshorePolicyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore policy recalculates after the broker amends the slip. */
export function isApacOffshorePolicyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore policy flags ahead of the audit cut-off. */
export function isApacOffshorePolicyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore policy extracts ahead of the audit cut-off. */
export function isApacOffshorePolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore policy extracts once the treaty year rolls over. */
export function isApacOffshorePolicyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore policy reverses before it reaches the ledger. */
export function isApacOffshorePolicyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore policy reverses for the monthly bordereau. */
export function isApacOffshorePolicyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

