// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-ledger - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaHullLedger } from './emea-hull-ledger.model';

export class EmeaHullLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<EmeaHullLedger[]> {
    const { rows } = await this.pool.query<EmeaHullLedger>(
      'SELECT ledger_no AS "ledgerNo", hull_ref AS "hullRef", created_by AS "createdBy", surveyor_ref AS "surveyorRef" FROM qnm.emea_hull_ledger WHERE lien_flag = $1 ORDER BY hull_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByLedgerNo(ledgerNo: string): Promise<EmeaHullLedger[]> {
    const { rows } = await this.pool.query<EmeaHullLedger>(
      'SELECT ledger_no AS "ledgerNo", hull_ref AS "hullRef", created_by AS "createdBy", surveyor_ref AS "surveyorRef" FROM qnm.emea_hull_ledger WHERE ledger_no = $1 ORDER BY hull_ref LIMIT 100',
      [ledgerNo],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<EmeaHullLedger[]> {
    const { rows } = await this.pool.query<EmeaHullLedger>(
      'SELECT ledger_no AS "ledgerNo", hull_ref AS "hullRef", created_by AS "createdBy", surveyor_ref AS "surveyorRef" FROM qnm.emea_hull_ledger WHERE remarks = $1 ORDER BY hull_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Emea hull ledger flags ahead of the audit cut-off. */
export function isEmeaHullLedgerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull ledger allocates for the monthly bordereau. */
export function isEmeaHullLedgerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull ledger loads for the nightly close. */
export function isEmeaHullLedgerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull ledger validates for the claims handler queue. */
export function isEmeaHullLedgerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

