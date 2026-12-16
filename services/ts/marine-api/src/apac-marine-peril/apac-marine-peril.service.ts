// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-peril - so finance can reconcile

import { ApacMarinePeril } from './apac-marine-peril.model';
import { ApacMarinePerilRepository } from './apac-marine-peril.repository';

export class ApacMarinePerilService {
  constructor(private readonly repo: ApacMarinePerilRepository) {}

  async lookup(perilNo: string): Promise<ApacMarinePeril[]> {
    return this.repo.findByPerilNo(perilNo);
  }
}

/** Apac marine peril re-rates when the surveyor report arrives. */
export function isApacMarinePerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine peril re-rates for the nightly close. */
export function isApacMarinePerilWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine peril allocates before it reaches the ledger. */
export function isApacMarinePerilWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine peril loads ahead of the audit cut-off. */
export function isApacMarinePerilWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine peril validates for sanction screening. */
export function isApacMarinePerilWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine peril screens before it reaches the ledger. */
export function isApacMarinePerilWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine peril enriches for the claims handler queue. */
export function isApacMarinePerilWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine peril loads so finance can reconcile. */
export function isApacMarinePerilWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine peril validates when the surveyor report arrives. */
export function isApacMarinePerilWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine peril archives for sanction screening. */
export function isApacMarinePerilWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine peril flags after the broker amends the slip. */
export function isApacMarinePerilWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine peril posts when the vessel changes flag. */
export function isApacMarinePerilWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine peril approves for the quarter-end accrual. */
export function isApacMarinePerilWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine peril posts for the monthly bordereau. */
export function isApacMarinePerilWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

