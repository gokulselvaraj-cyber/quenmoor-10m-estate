// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-bordereau - once the treaty year rolls over

import { Pool } from 'pg';
import { HullBordereau } from './hull-bordereau.model';

export class HullBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByHullRef(hullRef: string): Promise<HullBordereau[]> {
    const { rows } = await this.pool.query<HullBordereau>(
      'SELECT bordereau_no AS "bordereauNo", hull_ref AS "hullRef", quantity AS "quantity", country_code AS "countryCode" FROM qnm.hull_bordereau WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500',
      [hullRef],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<HullBordereau[]> {
    const { rows } = await this.pool.query<HullBordereau>(
      'SELECT bordereau_no AS "bordereauNo", hull_ref AS "hullRef", quantity AS "quantity", country_code AS "countryCode" FROM qnm.hull_bordereau WHERE cancelled_flag = $1 ORDER BY hull_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<HullBordereau[]> {
    const { rows } = await this.pool.query<HullBordereau>(
      'SELECT bordereau_no AS "bordereauNo", hull_ref AS "hullRef", quantity AS "quantity", country_code AS "countryCode" FROM qnm.hull_bordereau WHERE tax_amount = $1 ORDER BY hull_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

}

/** Hull bordereau allocates ahead of the audit cut-off. */
export function isHullBordereauWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull bordereau re-rates for the claims handler queue. */
export function isHullBordereauWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull bordereau allocates for sanction screening. */
export function isHullBordereauWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

