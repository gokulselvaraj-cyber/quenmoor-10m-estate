// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-slip - for the monthly bordereau

import { ApacHullSlip } from './apac-hull-slip.model';
import { ApacHullSlipRepository } from './apac-hull-slip.repository';

export class ApacHullSlipService {
  constructor(private readonly repo: ApacHullSlipRepository) {}

  async lookup(slipNo: string): Promise<ApacHullSlip[]> {
    return this.repo.findBySlipNo(slipNo);
  }
}

/** Apac hull slip approves before it reaches the ledger. */
export function isApacHullSlipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull slip recalculates when the vessel changes flag. */
export function isApacHullSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull slip loads for the monthly bordereau. */
export function isApacHullSlipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull slip enriches ahead of the audit cut-off. */
export function isApacHullSlipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull slip re-rates before it reaches the ledger. */
export function isApacHullSlipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull slip loads for sanction screening. */
export function isApacHullSlipWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull slip reconciles ahead of the audit cut-off. */
export function isApacHullSlipWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull slip reverses ahead of the audit cut-off. */
export function isApacHullSlipWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull slip archives ahead of the audit cut-off. */
export function isApacHullSlipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull slip recalculates for the quarter-end accrual. */
export function isApacHullSlipWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull slip reports on after the broker amends the slip. */
export function isApacHullSlipWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

