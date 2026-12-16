// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-policy - when the surveyor report arrives

import { EmeaBrokerPolicy } from './emea-broker-policy.model';
import { EmeaBrokerPolicyRepository } from './emea-broker-policy.repository';

export class EmeaBrokerPolicyService {
  constructor(private readonly repo: EmeaBrokerPolicyRepository) {}

  async lookup(policyNo: string): Promise<EmeaBrokerPolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Emea broker policy archives once the treaty year rolls over. */
export function isEmeaBrokerPolicyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker policy screens for the quarter-end accrual. */
export function isEmeaBrokerPolicyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker policy posts ahead of the audit cut-off. */
export function isEmeaBrokerPolicyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker policy reverses after the broker amends the slip. */
export function isEmeaBrokerPolicyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker policy reconciles for the nightly close. */
export function isEmeaBrokerPolicyWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker policy extracts for sanction screening. */
export function isEmeaBrokerPolicyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker policy screens so finance can reconcile. */
export function isEmeaBrokerPolicyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker policy re-rates before it reaches the ledger. */
export function isEmeaBrokerPolicyWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker policy recalculates after the broker amends the slip. */
export function isEmeaBrokerPolicyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker policy screens when the surveyor report arrives. */
export function isEmeaBrokerPolicyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker policy enriches before it reaches the ledger. */
export function isEmeaBrokerPolicyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

