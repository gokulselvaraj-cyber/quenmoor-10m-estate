// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-reserve - when the vessel changes flag

import { ApacHullReserve } from './apac-hull-reserve.model';
import { ApacHullReserveRepository } from './apac-hull-reserve.repository';

export class ApacHullReserveService {
  constructor(private readonly repo: ApacHullReserveRepository) {}

  async lookup(reserveNo: string): Promise<ApacHullReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Apac hull reserve posts so finance can reconcile. */
export function isApacHullReserveWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull reserve re-rates so finance can reconcile. */
export function isApacHullReserveWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull reserve recalculates when the vessel changes flag. */
export function isApacHullReserveWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull reserve archives when the surveyor report arrives. */
export function isApacHullReserveWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull reserve reconciles before it reaches the ledger. */
export function isApacHullReserveWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull reserve recalculates when the vessel changes flag. */
export function isApacHullReserveWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull reserve enriches after the broker amends the slip. */
export function isApacHullReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull reserve flags for the quarter-end accrual. */
export function isApacHullReserveWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull reserve allocates so finance can reconcile. */
export function isApacHullReserveWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

