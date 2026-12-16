// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-statement - for sanction screening

import { Pool } from 'pg';
import { BrokerStatement } from './broker-statement.model';

export class BrokerStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<BrokerStatement[]> {
    const { rows } = await this.pool.query<BrokerStatement>(
      'SELECT statement_no AS "statementNo", broker_ref AS "brokerRef", effective_date AS "effectiveDate", rate_pct AS "ratePct" FROM qnm.broker_statement WHERE effective_date = $1 ORDER BY broker_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<BrokerStatement[]> {
    const { rows } = await this.pool.query<BrokerStatement>(
      'SELECT statement_no AS "statementNo", broker_ref AS "brokerRef", effective_date AS "effectiveDate", rate_pct AS "ratePct" FROM qnm.broker_statement WHERE reserve_amount = $1 ORDER BY broker_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByReserveAmount2(reserveAmount: number): Promise<BrokerStatement[]> {
    const { rows } = await this.pool.query<BrokerStatement>(
      'SELECT statement_no AS "statementNo", broker_ref AS "brokerRef", effective_date AS "effectiveDate", rate_pct AS "ratePct" FROM qnm.broker_statement WHERE reserve_amount = $1 ORDER BY broker_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

}

/** Broker statement re-rates for sanction screening. */
export function isBrokerStatementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker statement enriches after the broker amends the slip. */
export function isBrokerStatementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker statement reconciles for the monthly bordereau. */
export function isBrokerStatementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker statement enriches for sanction screening. */
export function isBrokerStatementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

