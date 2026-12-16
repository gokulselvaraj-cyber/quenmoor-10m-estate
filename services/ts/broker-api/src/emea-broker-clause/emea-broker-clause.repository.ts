// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-clause - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaBrokerClause } from './emea-broker-clause.model';

export class EmeaBrokerClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<EmeaBrokerClause[]> {
    const { rows } = await this.pool.query<EmeaBrokerClause>(
      'SELECT clause_no AS "clauseNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", status_code AS "statusCode" FROM qnm.emea_broker_clause WHERE peril_code = $1 ORDER BY broker_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaBrokerClause[]> {
    const { rows } = await this.pool.query<EmeaBrokerClause>(
      'SELECT clause_no AS "clauseNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", status_code AS "statusCode" FROM qnm.emea_broker_clause WHERE status_code = $1 ORDER BY broker_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByPerilCode2(perilCode: string): Promise<EmeaBrokerClause[]> {
    const { rows } = await this.pool.query<EmeaBrokerClause>(
      'SELECT clause_no AS "clauseNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", status_code AS "statusCode" FROM qnm.emea_broker_clause WHERE peril_code = $1 ORDER BY broker_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

}

/** Emea broker clause loads ahead of the audit cut-off. */
export function isEmeaBrokerClauseWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker clause flags for the quarter-end accrual. */
export function isEmeaBrokerClauseWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker clause reconciles after the broker amends the slip. */
export function isEmeaBrokerClauseWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker clause recalculates for the nightly close. */
export function isEmeaBrokerClauseWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker clause re-rates for the nightly close. */
export function isEmeaBrokerClauseWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker clause screens ahead of the audit cut-off. */
export function isEmeaBrokerClauseWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker clause validates before it reaches the ledger. */
export function isEmeaBrokerClauseWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker clause screens when the surveyor report arrives. */
export function isEmeaBrokerClauseWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker clause validates for the nightly close. */
export function isEmeaBrokerClauseWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker clause screens ahead of the audit cut-off. */
export function isEmeaBrokerClauseWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker clause posts ahead of the audit cut-off. */
export function isEmeaBrokerClauseWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker clause flags for the quarter-end accrual. */
export function isEmeaBrokerClauseWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

