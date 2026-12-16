// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-reserve - ahead of the audit cut-off

import { EmeaReinsuranceReserve } from './emea-reinsurance-reserve.model';
import { EmeaReinsuranceReserveRepository } from './emea-reinsurance-reserve.repository';

export class EmeaReinsuranceReserveService {
  constructor(private readonly repo: EmeaReinsuranceReserveRepository) {}

  async lookup(reserveNo: string): Promise<EmeaReinsuranceReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Emea reinsurance reserve allocates before it reaches the ledger. */
export function isEmeaReinsuranceReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve archives for the nightly close. */
export function isEmeaReinsuranceReserveWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve allocates for the quarter-end accrual. */
export function isEmeaReinsuranceReserveWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve approves when the surveyor report arrives. */
export function isEmeaReinsuranceReserveWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve flags for sanction screening. */
export function isEmeaReinsuranceReserveWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve reports on so finance can reconcile. */
export function isEmeaReinsuranceReserveWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve screens for the nightly close. */
export function isEmeaReinsuranceReserveWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve enriches so finance can reconcile. */
export function isEmeaReinsuranceReserveWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

