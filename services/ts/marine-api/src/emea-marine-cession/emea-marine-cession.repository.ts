// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-cession - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaMarineCession } from './emea-marine-cession.model';

export class EmeaMarineCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<EmeaMarineCession[]> {
    const { rows } = await this.pool.query<EmeaMarineCession>(
      'SELECT cession_no AS "cessionNo", marine_ref AS "marineRef", expiry_date AS "expiryDate", rate_pct AS "ratePct" FROM qnm.emea_marine_cession WHERE treaty_ref = $1 ORDER BY marine_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByCessionNo(cessionNo: string): Promise<EmeaMarineCession[]> {
    const { rows } = await this.pool.query<EmeaMarineCession>(
      'SELECT cession_no AS "cessionNo", marine_ref AS "marineRef", expiry_date AS "expiryDate", rate_pct AS "ratePct" FROM qnm.emea_marine_cession WHERE cession_no = $1 ORDER BY marine_ref LIMIT 500',
      [cessionNo],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<EmeaMarineCession[]> {
    const { rows } = await this.pool.query<EmeaMarineCession>(
      'SELECT cession_no AS "cessionNo", marine_ref AS "marineRef", expiry_date AS "expiryDate", rate_pct AS "ratePct" FROM qnm.emea_marine_cession WHERE remarks = $1 ORDER BY marine_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Emea marine cession posts for the claims handler queue. */
export function isEmeaMarineCessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine cession validates for the nightly close. */
export function isEmeaMarineCessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

