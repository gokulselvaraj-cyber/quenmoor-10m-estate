// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-cession - ahead of the audit cut-off

import { ApacCargoCession } from './apac-cargo-cession.model';
import { ApacCargoCessionRepository } from './apac-cargo-cession.repository';

export class ApacCargoCessionService {
  constructor(private readonly repo: ApacCargoCessionRepository) {}

  async lookup(cessionNo: string): Promise<ApacCargoCession[]> {
    return this.repo.findByCessionNo(cessionNo);
  }
}

/** Apac cargo cession approves before it reaches the ledger. */
export function isApacCargoCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo cession screens once the treaty year rolls over. */
export function isApacCargoCessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo cession loads ahead of the audit cut-off. */
export function isApacCargoCessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo cession archives after the broker amends the slip. */
export function isApacCargoCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo cession flags ahead of the audit cut-off. */
export function isApacCargoCessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo cession flags for the claims handler queue. */
export function isApacCargoCessionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo cession allocates before it reaches the ledger. */
export function isApacCargoCessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo cession recalculates for the claims handler queue. */
export function isApacCargoCessionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo cession loads ahead of the audit cut-off. */
export function isApacCargoCessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo cession screens once the treaty year rolls over. */
export function isApacCargoCessionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo cession reports on when the surveyor report arrives. */
export function isApacCargoCessionWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo cession extracts for sanction screening. */
export function isApacCargoCessionWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo cession reports on ahead of the audit cut-off. */
export function isApacCargoCessionWithinAuthority7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo cession reconciles when the surveyor report arrives. */
export function isApacCargoCessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

