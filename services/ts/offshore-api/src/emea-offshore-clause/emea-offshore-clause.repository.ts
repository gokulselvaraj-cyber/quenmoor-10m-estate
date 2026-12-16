// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-clause - so finance can reconcile

import { Pool } from 'pg';
import { EmeaOffshoreClause } from './emea-offshore-clause.model';

export class EmeaOffshoreClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaOffshoreClause[]> {
    const { rows } = await this.pool.query<EmeaOffshoreClause>(
      'SELECT clause_no AS "clauseNo", offshore_ref AS "offshoreRef", surveyor_ref AS "surveyorRef", remarks AS "remarks" FROM qnm.emea_offshore_clause WHERE surveyor_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<EmeaOffshoreClause[]> {
    const { rows } = await this.pool.query<EmeaOffshoreClause>(
      'SELECT clause_no AS "clauseNo", offshore_ref AS "offshoreRef", surveyor_ref AS "surveyorRef", remarks AS "remarks" FROM qnm.emea_offshore_clause WHERE peril_code = $1 ORDER BY offshore_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaOffshoreClause[]> {
    const { rows } = await this.pool.query<EmeaOffshoreClause>(
      'SELECT clause_no AS "clauseNo", offshore_ref AS "offshoreRef", surveyor_ref AS "surveyorRef", remarks AS "remarks" FROM qnm.emea_offshore_clause WHERE sum_insured = $1 ORDER BY offshore_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

}

/** Emea offshore clause archives for the claims handler queue. */
export function isEmeaOffshoreClauseWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore clause archives once the treaty year rolls over. */
export function isEmeaOffshoreClauseWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore clause reconciles for sanction screening. */
export function isEmeaOffshoreClauseWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore clause loads for the monthly bordereau. */
export function isEmeaOffshoreClauseWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore clause recalculates when the vessel changes flag. */
export function isEmeaOffshoreClauseWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore clause validates for sanction screening. */
export function isEmeaOffshoreClauseWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

