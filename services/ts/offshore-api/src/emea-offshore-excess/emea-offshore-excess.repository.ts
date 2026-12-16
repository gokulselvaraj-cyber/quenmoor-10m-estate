// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-excess - for the claims handler queue

import { Pool } from 'pg';
import { EmeaOffshoreExcess } from './emea-offshore-excess.model';

export class EmeaOffshoreExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<EmeaOffshoreExcess[]> {
    const { rows } = await this.pool.query<EmeaOffshoreExcess>(
      'SELECT excess_no AS "excessNo", offshore_ref AS "offshoreRef", remarks AS "remarks", contact_email AS "contactEmail" FROM qnm.emea_offshore_excess WHERE contact_email = $1 ORDER BY offshore_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaOffshoreExcess[]> {
    const { rows } = await this.pool.query<EmeaOffshoreExcess>(
      'SELECT excess_no AS "excessNo", offshore_ref AS "offshoreRef", remarks AS "remarks", contact_email AS "contactEmail" FROM qnm.emea_offshore_excess WHERE lien_flag = $1 ORDER BY offshore_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByExcessNo(excessNo: string): Promise<EmeaOffshoreExcess[]> {
    const { rows } = await this.pool.query<EmeaOffshoreExcess>(
      'SELECT excess_no AS "excessNo", offshore_ref AS "offshoreRef", remarks AS "remarks", contact_email AS "contactEmail" FROM qnm.emea_offshore_excess WHERE excess_no = $1 ORDER BY offshore_ref LIMIT 100',
      [excessNo],
    );
    return rows;
  }

}

/** Emea offshore excess archives for sanction screening. */
export function isEmeaOffshoreExcessWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore excess archives for the quarter-end accrual. */
export function isEmeaOffshoreExcessWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

