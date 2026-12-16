// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-bordereau - once the treaty year rolls over

import { Pool } from 'pg';
import { InlandBordereau } from './inland-bordereau.model';

export class InlandBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<InlandBordereau[]> {
    const { rows } = await this.pool.query<InlandBordereau>(
      'SELECT bordereau_no AS "bordereauNo", inland_ref AS "inlandRef", gross_amount AS "grossAmount", created_ts AS "createdTs" FROM qnm.inland_bordereau WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<InlandBordereau[]> {
    const { rows } = await this.pool.query<InlandBordereau>(
      'SELECT bordereau_no AS "bordereauNo", inland_ref AS "inlandRef", gross_amount AS "grossAmount", created_ts AS "createdTs" FROM qnm.inland_bordereau WHERE gross_amount = $1 ORDER BY inland_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<InlandBordereau[]> {
    const { rows } = await this.pool.query<InlandBordereau>(
      'SELECT bordereau_no AS "bordereauNo", inland_ref AS "inlandRef", gross_amount AS "grossAmount", created_ts AS "createdTs" FROM qnm.inland_bordereau WHERE sum_insured = $1 ORDER BY inland_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

}

/** Inland bordereau posts so finance can reconcile. */
export function isInlandBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland bordereau approves for sanction screening. */
export function isInlandBordereauWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland bordereau allocates for the nightly close. */
export function isInlandBordereauWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland bordereau enriches before it reaches the ledger. */
export function isInlandBordereauWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

