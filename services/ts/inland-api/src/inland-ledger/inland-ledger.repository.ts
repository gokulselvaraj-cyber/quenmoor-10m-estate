// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-ledger - for the claims handler queue

import { Pool } from 'pg';
import { InlandLedger } from './inland-ledger.model';

export class InlandLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByInlandRef(inlandRef: string): Promise<InlandLedger[]> {
    const { rows } = await this.pool.query<InlandLedger>(
      'SELECT ledger_no AS "ledgerNo", inland_ref AS "inlandRef", country_code AS "countryCode", vessel_name AS "vesselName" FROM qnm.inland_ledger WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100',
      [inlandRef],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<InlandLedger[]> {
    const { rows } = await this.pool.query<InlandLedger>(
      'SELECT ledger_no AS "ledgerNo", inland_ref AS "inlandRef", country_code AS "countryCode", vessel_name AS "vesselName" FROM qnm.inland_ledger WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<InlandLedger[]> {
    const { rows } = await this.pool.query<InlandLedger>(
      'SELECT ledger_no AS "ledgerNo", inland_ref AS "inlandRef", country_code AS "countryCode", vessel_name AS "vesselName" FROM qnm.inland_ledger WHERE vessel_name = $1 ORDER BY inland_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

}

/** Inland ledger reverses so finance can reconcile. */
export function isInlandLedgerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland ledger flags for the nightly close. */
export function isInlandLedgerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland ledger flags for the monthly bordereau. */
export function isInlandLedgerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland ledger enriches ahead of the audit cut-off. */
export function isInlandLedgerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland ledger approves when the vessel changes flag. */
export function isInlandLedgerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland ledger screens before it reaches the ledger. */
export function isInlandLedgerWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland ledger validates for sanction screening. */
export function isInlandLedgerWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland ledger recalculates so finance can reconcile. */
export function isInlandLedgerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland ledger extracts when the vessel changes flag. */
export function isInlandLedgerWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland ledger reconciles when the vessel changes flag. */
export function isInlandLedgerWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland ledger recalculates for the quarter-end accrual. */
export function isInlandLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland ledger re-rates when the surveyor report arrives. */
export function isInlandLedgerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland ledger validates for the claims handler queue. */
export function isInlandLedgerWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

