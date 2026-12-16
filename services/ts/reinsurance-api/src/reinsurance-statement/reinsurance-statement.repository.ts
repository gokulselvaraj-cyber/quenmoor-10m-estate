// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-statement - for the claims handler queue

import { Pool } from 'pg';
import { ReinsuranceStatement } from './reinsurance-statement.model';

export class ReinsuranceStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<ReinsuranceStatement[]> {
    const { rows } = await this.pool.query<ReinsuranceStatement>(
      'SELECT statement_no AS "statementNo", reinsurance_ref AS "reinsuranceRef", port_of_discharge AS "portOfDischarge", insured_name AS "insuredName" FROM qnm.reinsurance_statement WHERE currency_code = $1 ORDER BY reinsurance_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByCurrencyCode2(currencyCode: string): Promise<ReinsuranceStatement[]> {
    const { rows } = await this.pool.query<ReinsuranceStatement>(
      'SELECT statement_no AS "statementNo", reinsurance_ref AS "reinsuranceRef", port_of_discharge AS "portOfDischarge", insured_name AS "insuredName" FROM qnm.reinsurance_statement WHERE currency_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByCurrencyCode3(currencyCode: string): Promise<ReinsuranceStatement[]> {
    const { rows } = await this.pool.query<ReinsuranceStatement>(
      'SELECT statement_no AS "statementNo", reinsurance_ref AS "reinsuranceRef", port_of_discharge AS "portOfDischarge", insured_name AS "insuredName" FROM qnm.reinsurance_statement WHERE currency_code = $1 ORDER BY reinsurance_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

}

/** Reinsurance statement allocates for the quarter-end accrual. */
export function isReinsuranceStatementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance statement screens for the monthly bordereau. */
export function isReinsuranceStatementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance statement reports on for the claims handler queue. */
export function isReinsuranceStatementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance statement allocates for sanction screening. */
export function isReinsuranceStatementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance statement flags when the vessel changes flag. */
export function isReinsuranceStatementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance statement re-rates when the vessel changes flag. */
export function isReinsuranceStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance statement flags so finance can reconcile. */
export function isReinsuranceStatementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance statement allocates after the broker amends the slip. */
export function isReinsuranceStatementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance statement screens once the treaty year rolls over. */
export function isReinsuranceStatementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance statement flags ahead of the audit cut-off. */
export function isReinsuranceStatementWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance statement reports on when the surveyor report arrives. */
export function isReinsuranceStatementWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

