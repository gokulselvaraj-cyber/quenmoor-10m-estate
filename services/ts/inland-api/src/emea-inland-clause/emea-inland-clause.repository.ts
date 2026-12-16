// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-clause - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaInlandClause } from './emea-inland-clause.model';

export class EmeaInlandClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<EmeaInlandClause[]> {
    const { rows } = await this.pool.query<EmeaInlandClause>(
      'SELECT clause_no AS "clauseNo", inland_ref AS "inlandRef", country_code AS "countryCode", port_of_discharge AS "portOfDischarge" FROM qnm.emea_inland_clause WHERE status_code = $1 ORDER BY inland_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<EmeaInlandClause[]> {
    const { rows } = await this.pool.query<EmeaInlandClause>(
      'SELECT clause_no AS "clauseNo", inland_ref AS "inlandRef", country_code AS "countryCode", port_of_discharge AS "portOfDischarge" FROM qnm.emea_inland_clause WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaInlandClause[]> {
    const { rows } = await this.pool.query<EmeaInlandClause>(
      'SELECT clause_no AS "clauseNo", inland_ref AS "inlandRef", country_code AS "countryCode", port_of_discharge AS "portOfDischarge" FROM qnm.emea_inland_clause WHERE insured_name = $1 ORDER BY inland_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

}

/** Emea inland clause posts once the treaty year rolls over. */
export function isEmeaInlandClauseWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland clause recalculates when the surveyor report arrives. */
export function isEmeaInlandClauseWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland clause reverses ahead of the audit cut-off. */
export function isEmeaInlandClauseWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland clause posts when the vessel changes flag. */
export function isEmeaInlandClauseWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland clause loads when the vessel changes flag. */
export function isEmeaInlandClauseWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

