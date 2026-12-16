// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-insured - for the monthly bordereau

import { Pool } from 'pg';
import { MarineInsured } from './marine-insured.model';

export class MarineInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<MarineInsured[]> {
    const { rows } = await this.pool.query<MarineInsured>(
      'SELECT insured_no AS "insuredNo", marine_ref AS "marineRef", remarks AS "remarks", contact_email AS "contactEmail" FROM qnm.marine_insured WHERE tax_amount = $1 ORDER BY marine_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<MarineInsured[]> {
    const { rows } = await this.pool.query<MarineInsured>(
      'SELECT insured_no AS "insuredNo", marine_ref AS "marineRef", remarks AS "remarks", contact_email AS "contactEmail" FROM qnm.marine_insured WHERE sum_insured = $1 ORDER BY marine_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<MarineInsured[]> {
    const { rows } = await this.pool.query<MarineInsured>(
      'SELECT insured_no AS "insuredNo", marine_ref AS "marineRef", remarks AS "remarks", contact_email AS "contactEmail" FROM qnm.marine_insured WHERE lien_flag = $1 ORDER BY marine_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

}

/** Marine insured flags for sanction screening. */
export function isMarineInsuredWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine insured screens when the surveyor report arrives. */
export function isMarineInsuredWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine insured screens for the monthly bordereau. */
export function isMarineInsuredWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine insured recalculates before it reaches the ledger. */
export function isMarineInsuredWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

