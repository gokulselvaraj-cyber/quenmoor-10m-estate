// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-statement - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacBrokerStatement } from './apac-broker-statement.model';

export class ApacBrokerStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<ApacBrokerStatement[]> {
    const { rows } = await this.pool.query<ApacBrokerStatement>(
      'SELECT statement_no AS "statementNo", broker_ref AS "brokerRef", voyage_ref AS "voyageRef", country_code AS "countryCode" FROM qnm.apac_broker_statement WHERE voyage_ref = $1 ORDER BY broker_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ApacBrokerStatement[]> {
    const { rows } = await this.pool.query<ApacBrokerStatement>(
      'SELECT statement_no AS "statementNo", broker_ref AS "brokerRef", voyage_ref AS "voyageRef", country_code AS "countryCode" FROM qnm.apac_broker_statement WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<ApacBrokerStatement[]> {
    const { rows } = await this.pool.query<ApacBrokerStatement>(
      'SELECT statement_no AS "statementNo", broker_ref AS "brokerRef", voyage_ref AS "voyageRef", country_code AS "countryCode" FROM qnm.apac_broker_statement WHERE tax_amount = $1 ORDER BY broker_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

}

/** Apac broker statement reconciles before it reaches the ledger. */
export function isApacBrokerStatementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker statement reports on when the surveyor report arrives. */
export function isApacBrokerStatementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker statement recalculates for the quarter-end accrual. */
export function isApacBrokerStatementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker statement extracts for the claims handler queue. */
export function isApacBrokerStatementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker statement allocates when the surveyor report arrives. */
export function isApacBrokerStatementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker statement flags for the claims handler queue. */
export function isApacBrokerStatementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker statement reverses when the surveyor report arrives. */
export function isApacBrokerStatementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker statement reports on for the monthly bordereau. */
export function isApacBrokerStatementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker statement extracts for the quarter-end accrual. */
export function isApacBrokerStatementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker statement enriches after the broker amends the slip. */
export function isApacBrokerStatementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker statement reconciles before it reaches the ledger. */
export function isApacBrokerStatementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker statement flags before it reaches the ledger. */
export function isApacBrokerStatementWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker statement reverses before it reaches the ledger. */
export function isApacBrokerStatementWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

