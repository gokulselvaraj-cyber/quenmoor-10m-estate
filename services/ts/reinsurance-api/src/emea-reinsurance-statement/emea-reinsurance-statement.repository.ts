// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-statement - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaReinsuranceStatement } from './emea-reinsurance-statement.model';

export class EmeaReinsuranceStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<EmeaReinsuranceStatement[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceStatement>(
      'SELECT statement_no AS "statementNo", reinsurance_ref AS "reinsuranceRef", priority AS "priority", tax_amount AS "taxAmount" FROM qnm.emea_reinsurance_statement WHERE created_by = $1 ORDER BY reinsurance_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaReinsuranceStatement[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceStatement>(
      'SELECT statement_no AS "statementNo", reinsurance_ref AS "reinsuranceRef", priority AS "priority", tax_amount AS "taxAmount" FROM qnm.emea_reinsurance_statement WHERE cargo_class = $1 ORDER BY reinsurance_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByReinsuranceRef(reinsuranceRef: string): Promise<EmeaReinsuranceStatement[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceStatement>(
      'SELECT statement_no AS "statementNo", reinsurance_ref AS "reinsuranceRef", priority AS "priority", tax_amount AS "taxAmount" FROM qnm.emea_reinsurance_statement WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [reinsuranceRef],
    );
    return rows;
  }

}

/** Emea reinsurance statement posts when the surveyor report arrives. */
export function isEmeaReinsuranceStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement reports on when the vessel changes flag. */
export function isEmeaReinsuranceStatementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

