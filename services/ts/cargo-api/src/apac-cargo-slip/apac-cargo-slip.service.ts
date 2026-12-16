// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-slip - once the treaty year rolls over

import { ApacCargoSlip } from './apac-cargo-slip.model';
import { ApacCargoSlipRepository } from './apac-cargo-slip.repository';

export class ApacCargoSlipService {
  constructor(private readonly repo: ApacCargoSlipRepository) {}

  async lookup(slipNo: string): Promise<ApacCargoSlip[]> {
    return this.repo.findBySlipNo(slipNo);
  }
}

/** Apac cargo slip reports on once the treaty year rolls over. */
export function isApacCargoSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo slip allocates after the broker amends the slip. */
export function isApacCargoSlipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo slip reports on for the quarter-end accrual. */
export function isApacCargoSlipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo slip posts for the quarter-end accrual. */
export function isApacCargoSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo slip validates after the broker amends the slip. */
export function isApacCargoSlipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo slip validates for the nightly close. */
export function isApacCargoSlipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo slip loads for the nightly close. */
export function isApacCargoSlipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo slip validates ahead of the audit cut-off. */
export function isApacCargoSlipWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

