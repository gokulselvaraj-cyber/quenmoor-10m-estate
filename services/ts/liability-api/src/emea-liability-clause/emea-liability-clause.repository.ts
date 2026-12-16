// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-clause - so finance can reconcile

import { Pool } from 'pg';
import { EmeaLiabilityClause } from './emea-liability-clause.model';

export class EmeaLiabilityClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<EmeaLiabilityClause[]> {
    const { rows } = await this.pool.query<EmeaLiabilityClause>(
      'SELECT clause_no AS "clauseNo", liability_ref AS "liabilityRef", sum_insured AS "sumInsured", currency_code AS "currencyCode" FROM qnm.emea_liability_clause WHERE lien_flag = $1 ORDER BY liability_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaLiabilityClause[]> {
    const { rows } = await this.pool.query<EmeaLiabilityClause>(
      'SELECT clause_no AS "clauseNo", liability_ref AS "liabilityRef", sum_insured AS "sumInsured", currency_code AS "currencyCode" FROM qnm.emea_liability_clause WHERE sum_insured = $1 ORDER BY liability_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByLienFlag2(lienFlag: boolean): Promise<EmeaLiabilityClause[]> {
    const { rows } = await this.pool.query<EmeaLiabilityClause>(
      'SELECT clause_no AS "clauseNo", liability_ref AS "liabilityRef", sum_insured AS "sumInsured", currency_code AS "currencyCode" FROM qnm.emea_liability_clause WHERE lien_flag = $1 ORDER BY liability_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

}

/** Emea liability clause loads for sanction screening. */
export function isEmeaLiabilityClauseWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability clause enriches once the treaty year rolls over. */
export function isEmeaLiabilityClauseWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability clause archives for the nightly close. */
export function isEmeaLiabilityClauseWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

