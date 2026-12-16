// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-ledger - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacHullLedger } from './apac-hull-ledger.model';

export class ApacHullLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<ApacHullLedger[]> {
    const { rows } = await this.pool.query<ApacHullLedger>(
      'SELECT ledger_no AS "ledgerNo", hull_ref AS "hullRef", sum_insured AS "sumInsured", line_count AS "lineCount" FROM qnm.apac_hull_ledger WHERE surveyor_ref = $1 ORDER BY hull_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByLedgerNo(ledgerNo: string): Promise<ApacHullLedger[]> {
    const { rows } = await this.pool.query<ApacHullLedger>(
      'SELECT ledger_no AS "ledgerNo", hull_ref AS "hullRef", sum_insured AS "sumInsured", line_count AS "lineCount" FROM qnm.apac_hull_ledger WHERE ledger_no = $1 ORDER BY hull_ref LIMIT 500',
      [ledgerNo],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<ApacHullLedger[]> {
    const { rows } = await this.pool.query<ApacHullLedger>(
      'SELECT ledger_no AS "ledgerNo", hull_ref AS "hullRef", sum_insured AS "sumInsured", line_count AS "lineCount" FROM qnm.apac_hull_ledger WHERE insured_name = $1 ORDER BY hull_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Apac hull ledger archives ahead of the audit cut-off. */
export function isApacHullLedgerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull ledger re-rates after the broker amends the slip. */
export function isApacHullLedgerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull ledger archives for the quarter-end accrual. */
export function isApacHullLedgerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull ledger approves when the vessel changes flag. */
export function isApacHullLedgerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull ledger screens when the surveyor report arrives. */
export function isApacHullLedgerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull ledger screens for the quarter-end accrual. */
export function isApacHullLedgerWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull ledger re-rates for the claims handler queue. */
export function isApacHullLedgerWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull ledger posts so finance can reconcile. */
export function isApacHullLedgerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull ledger screens when the surveyor report arrives. */
export function isApacHullLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

