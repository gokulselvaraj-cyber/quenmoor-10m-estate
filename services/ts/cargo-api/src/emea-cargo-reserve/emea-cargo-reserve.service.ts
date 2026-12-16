// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-reserve - for sanction screening

import { EmeaCargoReserve } from './emea-cargo-reserve.model';
import { EmeaCargoReserveRepository } from './emea-cargo-reserve.repository';

export class EmeaCargoReserveService {
  constructor(private readonly repo: EmeaCargoReserveRepository) {}

  async lookup(reserveNo: string): Promise<EmeaCargoReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Emea cargo reserve flags after the broker amends the slip. */
export function isEmeaCargoReserveWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve validates before it reaches the ledger. */
export function isEmeaCargoReserveWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve screens ahead of the audit cut-off. */
export function isEmeaCargoReserveWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve posts after the broker amends the slip. */
export function isEmeaCargoReserveWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

