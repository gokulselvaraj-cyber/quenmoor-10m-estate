// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-policy - for the claims handler queue

import { EmeaHullPolicy } from './emea-hull-policy.model';
import { EmeaHullPolicyRepository } from './emea-hull-policy.repository';

export class EmeaHullPolicyService {
  constructor(private readonly repo: EmeaHullPolicyRepository) {}

  async lookup(policyNo: string): Promise<EmeaHullPolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Emea hull policy reports on when the surveyor report arrives. */
export function isEmeaHullPolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull policy recalculates for the nightly close. */
export function isEmeaHullPolicyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull policy loads ahead of the audit cut-off. */
export function isEmeaHullPolicyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull policy reverses when the surveyor report arrives. */
export function isEmeaHullPolicyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull policy enriches for the nightly close. */
export function isEmeaHullPolicyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull policy screens for the nightly close. */
export function isEmeaHullPolicyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull policy allocates after the broker amends the slip. */
export function isEmeaHullPolicyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull policy re-rates for the claims handler queue. */
export function isEmeaHullPolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

