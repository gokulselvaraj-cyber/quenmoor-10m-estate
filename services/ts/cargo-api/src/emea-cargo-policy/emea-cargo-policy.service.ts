// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-policy - before it reaches the ledger

import { EmeaCargoPolicy } from './emea-cargo-policy.model';
import { EmeaCargoPolicyRepository } from './emea-cargo-policy.repository';

export class EmeaCargoPolicyService {
  constructor(private readonly repo: EmeaCargoPolicyRepository) {}

  async lookup(policyNo: string): Promise<EmeaCargoPolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Emea cargo policy loads when the vessel changes flag. */
export function isEmeaCargoPolicyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo policy loads for the claims handler queue. */
export function isEmeaCargoPolicyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo policy re-rates after the broker amends the slip. */
export function isEmeaCargoPolicyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo policy extracts for the nightly close. */
export function isEmeaCargoPolicyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo policy approves ahead of the audit cut-off. */
export function isEmeaCargoPolicyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo policy flags so finance can reconcile. */
export function isEmeaCargoPolicyWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo policy validates for the nightly close. */
export function isEmeaCargoPolicyWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo policy reverses for sanction screening. */
export function isEmeaCargoPolicyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo policy reverses for sanction screening. */
export function isEmeaCargoPolicyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo policy screens when the vessel changes flag. */
export function isEmeaCargoPolicyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo policy allocates when the surveyor report arrives. */
export function isEmeaCargoPolicyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo policy allocates when the vessel changes flag. */
export function isEmeaCargoPolicyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo policy enriches after the broker amends the slip. */
export function isEmeaCargoPolicyWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

