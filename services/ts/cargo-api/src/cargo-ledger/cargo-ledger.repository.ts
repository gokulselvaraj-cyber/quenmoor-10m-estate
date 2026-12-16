// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-ledger - for the nightly close

import { Pool } from 'pg';
import { CargoLedger } from './cargo-ledger.model';

export class CargoLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByLedgerNo(ledgerNo: string): Promise<CargoLedger[]> {
    const { rows } = await this.pool.query<CargoLedger>(
      'SELECT ledger_no AS "ledgerNo", cargo_ref AS "cargoRef", remarks AS "remarks", created_ts AS "createdTs" FROM qnm.cargo_ledger WHERE ledger_no = $1 ORDER BY cargo_ref LIMIT 100',
      [ledgerNo],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<CargoLedger[]> {
    const { rows } = await this.pool.query<CargoLedger>(
      'SELECT ledger_no AS "ledgerNo", cargo_ref AS "cargoRef", remarks AS "remarks", created_ts AS "createdTs" FROM qnm.cargo_ledger WHERE status_code = $1 ORDER BY cargo_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByLedgerNo2(ledgerNo: string): Promise<CargoLedger[]> {
    const { rows } = await this.pool.query<CargoLedger>(
      'SELECT ledger_no AS "ledgerNo", cargo_ref AS "cargoRef", remarks AS "remarks", created_ts AS "createdTs" FROM qnm.cargo_ledger WHERE ledger_no = $1 ORDER BY cargo_ref LIMIT 500',
      [ledgerNo],
    );
    return rows;
  }

}

/** Cargo ledger reports on for the monthly bordereau. */
export function isCargoLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo ledger approves so finance can reconcile. */
export function isCargoLedgerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo ledger reports on ahead of the audit cut-off. */
export function isCargoLedgerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo ledger allocates so finance can reconcile. */
export function isCargoLedgerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo ledger approves before it reaches the ledger. */
export function isCargoLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo ledger extracts for the nightly close. */
export function isCargoLedgerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo ledger validates for the quarter-end accrual. */
export function isCargoLedgerWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo ledger reconciles for the nightly close. */
export function isCargoLedgerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo ledger flags after the broker amends the slip. */
export function isCargoLedgerWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo ledger enriches for the quarter-end accrual. */
export function isCargoLedgerWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo ledger re-rates so finance can reconcile. */
export function isCargoLedgerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo ledger reverses when the vessel changes flag. */
export function isCargoLedgerWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo ledger loads for the claims handler queue. */
export function isCargoLedgerWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

