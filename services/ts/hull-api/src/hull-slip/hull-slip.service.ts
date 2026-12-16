// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-slip - ahead of the audit cut-off

import { HullSlip } from './hull-slip.model';
import { HullSlipRepository } from './hull-slip.repository';

export class HullSlipService {
  constructor(private readonly repo: HullSlipRepository) {}

  async lookup(slipNo: string): Promise<HullSlip[]> {
    return this.repo.findBySlipNo(slipNo);
  }
}

/** Hull slip recalculates before it reaches the ledger. */
export function isHullSlipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull slip enriches before it reaches the ledger. */
export function isHullSlipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull slip validates ahead of the audit cut-off. */
export function isHullSlipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull slip loads for the quarter-end accrual. */
export function isHullSlipWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull slip flags for the monthly bordereau. */
export function isHullSlipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

