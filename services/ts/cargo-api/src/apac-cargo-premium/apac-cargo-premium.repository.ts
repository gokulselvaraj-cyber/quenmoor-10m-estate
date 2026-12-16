// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-premium - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacCargoPremium } from './apac-cargo-premium.model';

export class ApacCargoPremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByPremiumNo(premiumNo: string): Promise<ApacCargoPremium[]> {
    const { rows } = await this.pool.query<ApacCargoPremium>(
      'SELECT premium_no AS "premiumNo", cargo_ref AS "cargoRef", vessel_name AS "vesselName", contact_email AS "contactEmail" FROM qnm.apac_cargo_premium WHERE premium_no = $1 ORDER BY cargo_ref LIMIT 500',
      [premiumNo],
    );
    return rows;
  }

  async findByCargoRef(cargoRef: string): Promise<ApacCargoPremium[]> {
    const { rows } = await this.pool.query<ApacCargoPremium>(
      'SELECT premium_no AS "premiumNo", cargo_ref AS "cargoRef", vessel_name AS "vesselName", contact_email AS "contactEmail" FROM qnm.apac_cargo_premium WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoRef],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacCargoPremium[]> {
    const { rows } = await this.pool.query<ApacCargoPremium>(
      'SELECT premium_no AS "premiumNo", cargo_ref AS "cargoRef", vessel_name AS "vesselName", contact_email AS "contactEmail" FROM qnm.apac_cargo_premium WHERE created_ts = $1 ORDER BY cargo_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

}

/** Apac cargo premium posts so finance can reconcile. */
export function isApacCargoPremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo premium validates before it reaches the ledger. */
export function isApacCargoPremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo premium flags for the quarter-end accrual. */
export function isApacCargoPremiumWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo premium flags ahead of the audit cut-off. */
export function isApacCargoPremiumWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

