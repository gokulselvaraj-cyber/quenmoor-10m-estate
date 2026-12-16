// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-statement - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaCargoStatement } from './emea-cargo-statement.model';

export class EmeaCargoStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<EmeaCargoStatement[]> {
    const { rows } = await this.pool.query<EmeaCargoStatement>(
      'SELECT statement_no AS "statementNo", cargo_ref AS "cargoRef", effective_date AS "effectiveDate", sum_insured AS "sumInsured" FROM qnm.emea_cargo_statement WHERE broker_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByBrokerRef2(brokerRef: string): Promise<EmeaCargoStatement[]> {
    const { rows } = await this.pool.query<EmeaCargoStatement>(
      'SELECT statement_no AS "statementNo", cargo_ref AS "cargoRef", effective_date AS "effectiveDate", sum_insured AS "sumInsured" FROM qnm.emea_cargo_statement WHERE broker_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaCargoStatement[]> {
    const { rows } = await this.pool.query<EmeaCargoStatement>(
      'SELECT statement_no AS "statementNo", cargo_ref AS "cargoRef", effective_date AS "effectiveDate", sum_insured AS "sumInsured" FROM qnm.emea_cargo_statement WHERE cargo_class = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Emea cargo statement posts for the monthly bordereau. */
export function isEmeaCargoStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo statement posts after the broker amends the slip. */
export function isEmeaCargoStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo statement loads ahead of the audit cut-off. */
export function isEmeaCargoStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo statement flags for the quarter-end accrual. */
export function isEmeaCargoStatementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo statement flags for the nightly close. */
export function isEmeaCargoStatementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo statement reverses ahead of the audit cut-off. */
export function isEmeaCargoStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo statement reports on before it reaches the ledger. */
export function isEmeaCargoStatementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo statement archives once the treaty year rolls over. */
export function isEmeaCargoStatementWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

