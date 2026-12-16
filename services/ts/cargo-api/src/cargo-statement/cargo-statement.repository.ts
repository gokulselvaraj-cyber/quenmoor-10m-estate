// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-statement - for the quarter-end accrual

import { Pool } from 'pg';
import { CargoStatement } from './cargo-statement.model';

export class CargoStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<CargoStatement[]> {
    const { rows } = await this.pool.query<CargoStatement>(
      'SELECT statement_no AS "statementNo", cargo_ref AS "cargoRef", lien_flag AS "lienFlag", country_code AS "countryCode" FROM qnm.cargo_statement WHERE currency_code = $1 ORDER BY cargo_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<CargoStatement[]> {
    const { rows } = await this.pool.query<CargoStatement>(
      'SELECT statement_no AS "statementNo", cargo_ref AS "cargoRef", lien_flag AS "lienFlag", country_code AS "countryCode" FROM qnm.cargo_statement WHERE contact_email = $1 ORDER BY cargo_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByStatementNo(statementNo: string): Promise<CargoStatement[]> {
    const { rows } = await this.pool.query<CargoStatement>(
      'SELECT statement_no AS "statementNo", cargo_ref AS "cargoRef", lien_flag AS "lienFlag", country_code AS "countryCode" FROM qnm.cargo_statement WHERE statement_no = $1 ORDER BY cargo_ref LIMIT 100',
      [statementNo],
    );
    return rows;
  }

}

/** Cargo statement extracts for the claims handler queue. */
export function isCargoStatementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo statement loads when the vessel changes flag. */
export function isCargoStatementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo statement enriches before it reaches the ledger. */
export function isCargoStatementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo statement extracts after the broker amends the slip. */
export function isCargoStatementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo statement approves when the vessel changes flag. */
export function isCargoStatementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo statement enriches once the treaty year rolls over. */
export function isCargoStatementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo statement re-rates for the monthly bordereau. */
export function isCargoStatementWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo statement validates ahead of the audit cut-off. */
export function isCargoStatementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo statement re-rates before it reaches the ledger. */
export function isCargoStatementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

