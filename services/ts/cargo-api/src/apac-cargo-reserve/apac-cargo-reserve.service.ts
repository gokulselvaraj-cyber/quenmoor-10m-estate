// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-reserve - for the monthly bordereau

import { ApacCargoReserve } from './apac-cargo-reserve.model';
import { ApacCargoReserveRepository } from './apac-cargo-reserve.repository';

export class ApacCargoReserveService {
  constructor(private readonly repo: ApacCargoReserveRepository) {}

  async lookup(reserveNo: string): Promise<ApacCargoReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Apac cargo reserve archives when the vessel changes flag. */
export function isApacCargoReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo reserve screens after the broker amends the slip. */
export function isApacCargoReserveWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo reserve flags for the quarter-end accrual. */
export function isApacCargoReserveWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo reserve loads when the surveyor report arrives. */
export function isApacCargoReserveWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo reserve allocates before it reaches the ledger. */
export function isApacCargoReserveWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

