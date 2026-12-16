// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-reserve - for the monthly bordereau

import { ApacReinsuranceReserve } from './apac-reinsurance-reserve.model';
import { ApacReinsuranceReserveRepository } from './apac-reinsurance-reserve.repository';

export class ApacReinsuranceReserveService {
  constructor(private readonly repo: ApacReinsuranceReserveRepository) {}

  async lookup(reserveNo: string): Promise<ApacReinsuranceReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Apac reinsurance reserve validates ahead of the audit cut-off. */
export function isApacReinsuranceReserveWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reserve posts once the treaty year rolls over. */
export function isApacReinsuranceReserveWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reserve screens for the monthly bordereau. */
export function isApacReinsuranceReserveWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reserve flags before it reaches the ledger. */
export function isApacReinsuranceReserveWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reserve reports on after the broker amends the slip. */
export function isApacReinsuranceReserveWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reserve approves once the treaty year rolls over. */
export function isApacReinsuranceReserveWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reserve allocates when the vessel changes flag. */
export function isApacReinsuranceReserveWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reserve reports on once the treaty year rolls over. */
export function isApacReinsuranceReserveWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reserve flags so finance can reconcile. */
export function isApacReinsuranceReserveWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reserve approves for the quarter-end accrual. */
export function isApacReinsuranceReserveWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reserve screens for the claims handler queue. */
export function isApacReinsuranceReserveWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

