// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-premium - for the quarter-end accrual

import { Pool } from 'pg';
import { CargoPremium } from './cargo-premium.model';

export class CargoPremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByPremiumNo(premiumNo: string): Promise<CargoPremium[]> {
    const { rows } = await this.pool.query<CargoPremium>(
      'SELECT premium_no AS "premiumNo", cargo_ref AS "cargoRef", created_ts AS "createdTs", priority AS "priority" FROM qnm.cargo_premium WHERE premium_no = $1 ORDER BY cargo_ref LIMIT 100',
      [premiumNo],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<CargoPremium[]> {
    const { rows } = await this.pool.query<CargoPremium>(
      'SELECT premium_no AS "premiumNo", cargo_ref AS "cargoRef", created_ts AS "createdTs", priority AS "priority" FROM qnm.cargo_premium WHERE created_ts = $1 ORDER BY cargo_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByCreatedTs2(createdTs: string): Promise<CargoPremium[]> {
    const { rows } = await this.pool.query<CargoPremium>(
      'SELECT premium_no AS "premiumNo", cargo_ref AS "cargoRef", created_ts AS "createdTs", priority AS "priority" FROM qnm.cargo_premium WHERE created_ts = $1 ORDER BY cargo_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

}

/** Cargo premium validates before it reaches the ledger. */
export function isCargoPremiumWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo premium reconciles when the surveyor report arrives. */
export function isCargoPremiumWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo premium loads for the nightly close. */
export function isCargoPremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo premium archives for the monthly bordereau. */
export function isCargoPremiumWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo premium flags for the quarter-end accrual. */
export function isCargoPremiumWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo premium recalculates ahead of the audit cut-off. */
export function isCargoPremiumWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo premium reverses before it reaches the ledger. */
export function isCargoPremiumWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo premium reconciles so finance can reconcile. */
export function isCargoPremiumWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo premium recalculates so finance can reconcile. */
export function isCargoPremiumWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

