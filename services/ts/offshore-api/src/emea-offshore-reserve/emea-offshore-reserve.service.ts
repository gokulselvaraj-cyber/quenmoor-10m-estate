// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-reserve - for the quarter-end accrual

import { EmeaOffshoreReserve } from './emea-offshore-reserve.model';
import { EmeaOffshoreReserveRepository } from './emea-offshore-reserve.repository';

export class EmeaOffshoreReserveService {
  constructor(private readonly repo: EmeaOffshoreReserveRepository) {}

  async lookup(reserveNo: string): Promise<EmeaOffshoreReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Emea offshore reserve re-rates so finance can reconcile. */
export function isEmeaOffshoreReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore reserve reverses once the treaty year rolls over. */
export function isEmeaOffshoreReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore reserve reconciles when the surveyor report arrives. */
export function isEmeaOffshoreReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore reserve allocates for the quarter-end accrual. */
export function isEmeaOffshoreReserveWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore reserve reconciles once the treaty year rolls over. */
export function isEmeaOffshoreReserveWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore reserve approves for the quarter-end accrual. */
export function isEmeaOffshoreReserveWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

