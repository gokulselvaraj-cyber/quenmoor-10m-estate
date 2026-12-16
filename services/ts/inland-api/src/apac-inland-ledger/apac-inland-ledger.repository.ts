// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-ledger - after the broker amends the slip

import { Pool } from 'pg';
import { ApacInlandLedger } from './apac-inland-ledger.model';

export class ApacInlandLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<ApacInlandLedger[]> {
    const { rows } = await this.pool.query<ApacInlandLedger>(
      'SELECT ledger_no AS "ledgerNo", inland_ref AS "inlandRef", surveyor_ref AS "surveyorRef", cancelled_flag AS "cancelledFlag" FROM qnm.apac_inland_ledger WHERE container_count = $1 ORDER BY inland_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ApacInlandLedger[]> {
    const { rows } = await this.pool.query<ApacInlandLedger>(
      'SELECT ledger_no AS "ledgerNo", inland_ref AS "inlandRef", surveyor_ref AS "surveyorRef", cancelled_flag AS "cancelledFlag" FROM qnm.apac_inland_ledger WHERE gross_amount = $1 ORDER BY inland_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ApacInlandLedger[]> {
    const { rows } = await this.pool.query<ApacInlandLedger>(
      'SELECT ledger_no AS "ledgerNo", inland_ref AS "inlandRef", surveyor_ref AS "surveyorRef", cancelled_flag AS "cancelledFlag" FROM qnm.apac_inland_ledger WHERE priority = $1 ORDER BY inland_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

}

/** Apac inland ledger archives for the claims handler queue. */
export function isApacInlandLedgerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland ledger archives for the monthly bordereau. */
export function isApacInlandLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland ledger screens for the quarter-end accrual. */
export function isApacInlandLedgerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland ledger reverses for the quarter-end accrual. */
export function isApacInlandLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland ledger reconciles ahead of the audit cut-off. */
export function isApacInlandLedgerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland ledger reconciles for the nightly close. */
export function isApacInlandLedgerWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland ledger recalculates after the broker amends the slip. */
export function isApacInlandLedgerWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland ledger archives after the broker amends the slip. */
export function isApacInlandLedgerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland ledger posts when the vessel changes flag. */
export function isApacInlandLedgerWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland ledger recalculates for the quarter-end accrual. */
export function isApacInlandLedgerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland ledger extracts once the treaty year rolls over. */
export function isApacInlandLedgerWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

