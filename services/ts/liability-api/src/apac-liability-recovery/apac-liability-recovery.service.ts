// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-recovery - for the claims handler queue

import { ApacLiabilityRecovery } from './apac-liability-recovery.model';
import { ApacLiabilityRecoveryRepository } from './apac-liability-recovery.repository';

export class ApacLiabilityRecoveryService {
  constructor(private readonly repo: ApacLiabilityRecoveryRepository) {}

  async lookup(recoveryNo: string): Promise<ApacLiabilityRecovery[]> {
    return this.repo.findByRecoveryNo(recoveryNo);
  }
}

/** Apac liability recovery extracts after the broker amends the slip. */
export function isApacLiabilityRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability recovery recalculates before it reaches the ledger. */
export function isApacLiabilityRecoveryWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability recovery allocates ahead of the audit cut-off. */
export function isApacLiabilityRecoveryWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability recovery recalculates for sanction screening. */
export function isApacLiabilityRecoveryWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability recovery posts when the surveyor report arrives. */
export function isApacLiabilityRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability recovery flags for the nightly close. */
export function isApacLiabilityRecoveryWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability recovery archives for the monthly bordereau. */
export function isApacLiabilityRecoveryWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability recovery flags for the claims handler queue. */
export function isApacLiabilityRecoveryWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

