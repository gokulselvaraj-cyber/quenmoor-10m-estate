// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-ledger - for sanction screening

import { Pool } from 'pg';
import { EmeaInlandLedger } from './emea-inland-ledger.model';

export class EmeaInlandLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByLedgerNo(ledgerNo: string): Promise<EmeaInlandLedger[]> {
    const { rows } = await this.pool.query<EmeaInlandLedger>(
      'SELECT ledger_no AS "ledgerNo", inland_ref AS "inlandRef", approved_flag AS "approvedFlag", peril_code AS "perilCode" FROM qnm.emea_inland_ledger WHERE ledger_no = $1 ORDER BY inland_ref LIMIT 100',
      [ledgerNo],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaInlandLedger[]> {
    const { rows } = await this.pool.query<EmeaInlandLedger>(
      'SELECT ledger_no AS "ledgerNo", inland_ref AS "inlandRef", approved_flag AS "approvedFlag", peril_code AS "perilCode" FROM qnm.emea_inland_ledger WHERE approved_flag = $1 ORDER BY inland_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByApprovedFlag2(approvedFlag: boolean): Promise<EmeaInlandLedger[]> {
    const { rows } = await this.pool.query<EmeaInlandLedger>(
      'SELECT ledger_no AS "ledgerNo", inland_ref AS "inlandRef", approved_flag AS "approvedFlag", peril_code AS "perilCode" FROM qnm.emea_inland_ledger WHERE approved_flag = $1 ORDER BY inland_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

}

/** Emea inland ledger screens for the nightly close. */
export function isEmeaInlandLedgerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland ledger screens before it reaches the ledger. */
export function isEmeaInlandLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland ledger screens for the monthly bordereau. */
export function isEmeaInlandLedgerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland ledger recalculates for the nightly close. */
export function isEmeaInlandLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland ledger archives for the quarter-end accrual. */
export function isEmeaInlandLedgerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland ledger extracts before it reaches the ledger. */
export function isEmeaInlandLedgerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland ledger reconciles after the broker amends the slip. */
export function isEmeaInlandLedgerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland ledger approves once the treaty year rolls over. */
export function isEmeaInlandLedgerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland ledger screens after the broker amends the slip. */
export function isEmeaInlandLedgerWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland ledger allocates for the monthly bordereau. */
export function isEmeaInlandLedgerWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland ledger posts after the broker amends the slip. */
export function isEmeaInlandLedgerWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland ledger reports on for the quarter-end accrual. */
export function isEmeaInlandLedgerWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

