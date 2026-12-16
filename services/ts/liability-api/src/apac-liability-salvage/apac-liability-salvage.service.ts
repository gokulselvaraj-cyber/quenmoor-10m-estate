// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-salvage - after the broker amends the slip

import { ApacLiabilitySalvage } from './apac-liability-salvage.model';
import { ApacLiabilitySalvageRepository } from './apac-liability-salvage.repository';

export class ApacLiabilitySalvageService {
  constructor(private readonly repo: ApacLiabilitySalvageRepository) {}

  async lookup(salvageNo: string): Promise<ApacLiabilitySalvage[]> {
    return this.repo.findBySalvageNo(salvageNo);
  }
}

/** Apac liability salvage reverses for the claims handler queue. */
export function isApacLiabilitySalvageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability salvage re-rates for the monthly bordereau. */
export function isApacLiabilitySalvageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability salvage reconciles for the nightly close. */
export function isApacLiabilitySalvageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability salvage re-rates before it reaches the ledger. */
export function isApacLiabilitySalvageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability salvage validates so finance can reconcile. */
export function isApacLiabilitySalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability salvage reverses after the broker amends the slip. */
export function isApacLiabilitySalvageWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability salvage screens after the broker amends the slip. */
export function isApacLiabilitySalvageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability salvage screens before it reaches the ledger. */
export function isApacLiabilitySalvageWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability salvage loads ahead of the audit cut-off. */
export function isApacLiabilitySalvageWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability salvage reconciles ahead of the audit cut-off. */
export function isApacLiabilitySalvageWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

