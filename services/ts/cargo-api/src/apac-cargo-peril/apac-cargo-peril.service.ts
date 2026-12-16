// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-peril - for the claims handler queue

import { ApacCargoPeril } from './apac-cargo-peril.model';
import { ApacCargoPerilRepository } from './apac-cargo-peril.repository';

export class ApacCargoPerilService {
  constructor(private readonly repo: ApacCargoPerilRepository) {}

  async lookup(perilNo: string): Promise<ApacCargoPeril[]> {
    return this.repo.findByPerilNo(perilNo);
  }
}

/** Apac cargo peril screens for the monthly bordereau. */
export function isApacCargoPerilWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo peril screens for the nightly close. */
export function isApacCargoPerilWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo peril extracts ahead of the audit cut-off. */
export function isApacCargoPerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo peril posts so finance can reconcile. */
export function isApacCargoPerilWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo peril flags once the treaty year rolls over. */
export function isApacCargoPerilWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo peril posts ahead of the audit cut-off. */
export function isApacCargoPerilWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo peril flags after the broker amends the slip. */
export function isApacCargoPerilWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo peril archives once the treaty year rolls over. */
export function isApacCargoPerilWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo peril allocates when the surveyor report arrives. */
export function isApacCargoPerilWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo peril reverses after the broker amends the slip. */
export function isApacCargoPerilWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo peril enriches after the broker amends the slip. */
export function isApacCargoPerilWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

