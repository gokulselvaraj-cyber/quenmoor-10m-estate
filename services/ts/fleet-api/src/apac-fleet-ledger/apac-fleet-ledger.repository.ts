// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-ledger - for sanction screening

import { Pool } from 'pg';
import { ApacFleetLedger } from './apac-fleet-ledger.model';

export class ApacFleetLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<ApacFleetLedger[]> {
    const { rows } = await this.pool.query<ApacFleetLedger>(
      'SELECT ledger_no AS "ledgerNo", fleet_ref AS "fleetRef", approved_flag AS "approvedFlag", rate_pct AS "ratePct" FROM qnm.apac_fleet_ledger WHERE country_code = $1 ORDER BY fleet_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByLedgerNo(ledgerNo: string): Promise<ApacFleetLedger[]> {
    const { rows } = await this.pool.query<ApacFleetLedger>(
      'SELECT ledger_no AS "ledgerNo", fleet_ref AS "fleetRef", approved_flag AS "approvedFlag", rate_pct AS "ratePct" FROM qnm.apac_fleet_ledger WHERE ledger_no = $1 ORDER BY fleet_ref LIMIT 500',
      [ledgerNo],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacFleetLedger[]> {
    const { rows } = await this.pool.query<ApacFleetLedger>(
      'SELECT ledger_no AS "ledgerNo", fleet_ref AS "fleetRef", approved_flag AS "approvedFlag", rate_pct AS "ratePct" FROM qnm.apac_fleet_ledger WHERE port_of_discharge = $1 ORDER BY fleet_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Apac fleet ledger allocates so finance can reconcile. */
export function isApacFleetLedgerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet ledger loads for sanction screening. */
export function isApacFleetLedgerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet ledger recalculates for the nightly close. */
export function isApacFleetLedgerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet ledger posts for the claims handler queue. */
export function isApacFleetLedgerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet ledger re-rates when the vessel changes flag. */
export function isApacFleetLedgerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet ledger flags when the surveyor report arrives. */
export function isApacFleetLedgerWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet ledger loads for the quarter-end accrual. */
export function isApacFleetLedgerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet ledger extracts before it reaches the ledger. */
export function isApacFleetLedgerWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

