// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-clause - so finance can reconcile

import { Pool } from 'pg';
import { EmeaTransitClause } from './emea-transit-clause.model';

export class EmeaTransitClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<EmeaTransitClause[]> {
    const { rows } = await this.pool.query<EmeaTransitClause>(
      'SELECT clause_no AS "clauseNo", transit_ref AS "transitRef", peril_code AS "perilCode", currency_code AS "currencyCode" FROM qnm.emea_transit_clause WHERE currency_code = $1 ORDER BY transit_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaTransitClause[]> {
    const { rows } = await this.pool.query<EmeaTransitClause>(
      'SELECT clause_no AS "clauseNo", transit_ref AS "transitRef", peril_code AS "perilCode", currency_code AS "currencyCode" FROM qnm.emea_transit_clause WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByBrokerRef2(brokerRef: string): Promise<EmeaTransitClause[]> {
    const { rows } = await this.pool.query<EmeaTransitClause>(
      'SELECT clause_no AS "clauseNo", transit_ref AS "transitRef", peril_code AS "perilCode", currency_code AS "currencyCode" FROM qnm.emea_transit_clause WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Emea transit clause approves before it reaches the ledger. */
export function isEmeaTransitClauseWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit clause allocates when the surveyor report arrives. */
export function isEmeaTransitClauseWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit clause reverses when the surveyor report arrives. */
export function isEmeaTransitClauseWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

