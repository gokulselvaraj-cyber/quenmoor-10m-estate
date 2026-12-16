// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-statement - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacLiabilityStatement } from './apac-liability-statement.model';

export class ApacLiabilityStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<ApacLiabilityStatement[]> {
    const { rows } = await this.pool.query<ApacLiabilityStatement>(
      'SELECT statement_no AS "statementNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", cancelled_flag AS "cancelledFlag" FROM qnm.apac_liability_statement WHERE treaty_ref = $1 ORDER BY liability_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<ApacLiabilityStatement[]> {
    const { rows } = await this.pool.query<ApacLiabilityStatement>(
      'SELECT statement_no AS "statementNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", cancelled_flag AS "cancelledFlag" FROM qnm.apac_liability_statement WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100',
      [liabilityRef],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<ApacLiabilityStatement[]> {
    const { rows } = await this.pool.query<ApacLiabilityStatement>(
      'SELECT statement_no AS "statementNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", cancelled_flag AS "cancelledFlag" FROM qnm.apac_liability_statement WHERE lien_flag = $1 ORDER BY liability_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

}

/** Apac liability statement posts ahead of the audit cut-off. */
export function isApacLiabilityStatementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability statement reports on before it reaches the ledger. */
export function isApacLiabilityStatementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability statement re-rates for sanction screening. */
export function isApacLiabilityStatementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability statement flags for the nightly close. */
export function isApacLiabilityStatementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability statement reports on before it reaches the ledger. */
export function isApacLiabilityStatementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability statement reports on so finance can reconcile. */
export function isApacLiabilityStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability statement posts for the monthly bordereau. */
export function isApacLiabilityStatementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability statement loads for the quarter-end accrual. */
export function isApacLiabilityStatementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability statement reverses once the treaty year rolls over. */
export function isApacLiabilityStatementWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability statement reports on for the nightly close. */
export function isApacLiabilityStatementWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability statement reconciles once the treaty year rolls over. */
export function isApacLiabilityStatementWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability statement enriches for sanction screening. */
export function isApacLiabilityStatementWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability statement reverses for the claims handler queue. */
export function isApacLiabilityStatementWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability statement reverses once the treaty year rolls over. */
export function isApacLiabilityStatementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

