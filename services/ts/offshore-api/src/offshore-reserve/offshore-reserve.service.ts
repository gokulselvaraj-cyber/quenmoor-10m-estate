// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-reserve - for the quarter-end accrual

import { OffshoreReserve } from './offshore-reserve.model';
import { OffshoreReserveRepository } from './offshore-reserve.repository';

export class OffshoreReserveService {
  constructor(private readonly repo: OffshoreReserveRepository) {}

  async lookup(reserveNo: string): Promise<OffshoreReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Offshore reserve recalculates before it reaches the ledger. */
export function isOffshoreReserveWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore reserve allocates when the vessel changes flag. */
export function isOffshoreReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore reserve flags for the claims handler queue. */
export function isOffshoreReserveWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore reserve flags for the quarter-end accrual. */
export function isOffshoreReserveWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

