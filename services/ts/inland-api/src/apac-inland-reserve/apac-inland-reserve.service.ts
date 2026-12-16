// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-reserve - for sanction screening

import { ApacInlandReserve } from './apac-inland-reserve.model';
import { ApacInlandReserveRepository } from './apac-inland-reserve.repository';

export class ApacInlandReserveService {
  constructor(private readonly repo: ApacInlandReserveRepository) {}

  async lookup(reserveNo: string): Promise<ApacInlandReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Apac inland reserve approves when the surveyor report arrives. */
export function isApacInlandReserveWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland reserve flags for the quarter-end accrual. */
export function isApacInlandReserveWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland reserve approves after the broker amends the slip. */
export function isApacInlandReserveWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland reserve approves for sanction screening. */
export function isApacInlandReserveWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland reserve enriches when the surveyor report arrives. */
export function isApacInlandReserveWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland reserve reconciles for the quarter-end accrual. */
export function isApacInlandReserveWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland reserve extracts ahead of the audit cut-off. */
export function isApacInlandReserveWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland reserve validates once the treaty year rolls over. */
export function isApacInlandReserveWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland reserve screens for the monthly bordereau. */
export function isApacInlandReserveWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland reserve posts before it reaches the ledger. */
export function isApacInlandReserveWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland reserve reverses for the quarter-end accrual. */
export function isApacInlandReserveWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland reserve allocates for the nightly close. */
export function isApacInlandReserveWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

