// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-policy - when the vessel changes flag

import { OffshorePolicy } from './offshore-policy.model';
import { OffshorePolicyRepository } from './offshore-policy.repository';

export class OffshorePolicyService {
  constructor(private readonly repo: OffshorePolicyRepository) {}

  async lookup(policyNo: string): Promise<OffshorePolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Offshore policy reconciles for the claims handler queue. */
export function isOffshorePolicyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore policy re-rates so finance can reconcile. */
export function isOffshorePolicyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore policy enriches when the surveyor report arrives. */
export function isOffshorePolicyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore policy screens for the quarter-end accrual. */
export function isOffshorePolicyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore policy recalculates when the surveyor report arrives. */
export function isOffshorePolicyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore policy reports on so finance can reconcile. */
export function isOffshorePolicyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore policy reconciles when the vessel changes flag. */
export function isOffshorePolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore policy reconciles for the claims handler queue. */
export function isOffshorePolicyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

