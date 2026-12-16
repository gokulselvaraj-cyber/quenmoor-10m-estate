// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-ledger - after the broker amends the slip

import { Pool } from 'pg';
import { FleetLedger } from './fleet-ledger.model';

export class FleetLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<FleetLedger[]> {
    const { rows } = await this.pool.query<FleetLedger>(
      'SELECT ledger_no AS "ledgerNo", fleet_ref AS "fleetRef", treaty_ref AS "treatyRef", updated_ts AS "updatedTs" FROM qnm.fleet_ledger WHERE vessel_name = $1 ORDER BY fleet_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<FleetLedger[]> {
    const { rows } = await this.pool.query<FleetLedger>(
      'SELECT ledger_no AS "ledgerNo", fleet_ref AS "fleetRef", treaty_ref AS "treatyRef", updated_ts AS "updatedTs" FROM qnm.fleet_ledger WHERE treaty_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<FleetLedger[]> {
    const { rows } = await this.pool.query<FleetLedger>(
      'SELECT ledger_no AS "ledgerNo", fleet_ref AS "fleetRef", treaty_ref AS "treatyRef", updated_ts AS "updatedTs" FROM qnm.fleet_ledger WHERE broker_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Fleet ledger screens ahead of the audit cut-off. */
export function isFleetLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet ledger enriches for sanction screening. */
export function isFleetLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet ledger re-rates when the surveyor report arrives. */
export function isFleetLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet ledger reports on for the quarter-end accrual. */
export function isFleetLedgerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet ledger archives for the claims handler queue. */
export function isFleetLedgerWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet ledger allocates for the monthly bordereau. */
export function isFleetLedgerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

