// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-reconciliation - after the broker amends the slip

import { Pool } from 'pg';
import { ApacFleetReconciliation } from './apac-fleet-reconciliation.model';

export class ApacFleetReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacFleetReconciliation[]> {
    const { rows } = await this.pool.query<ApacFleetReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", fleet_ref AS "fleetRef", created_by AS "createdBy", net_amount AS "netAmount" FROM qnm.apac_fleet_reconciliation WHERE cancelled_flag = $1 ORDER BY fleet_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ApacFleetReconciliation[]> {
    const { rows } = await this.pool.query<ApacFleetReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", fleet_ref AS "fleetRef", created_by AS "createdBy", net_amount AS "netAmount" FROM qnm.apac_fleet_reconciliation WHERE updated_ts = $1 ORDER BY fleet_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByFleetRef(fleetRef: string): Promise<ApacFleetReconciliation[]> {
    const { rows } = await this.pool.query<ApacFleetReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", fleet_ref AS "fleetRef", created_by AS "createdBy", net_amount AS "netAmount" FROM qnm.apac_fleet_reconciliation WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [fleetRef],
    );
    return rows;
  }

}

/** Apac fleet reconciliation allocates ahead of the audit cut-off. */
export function isApacFleetReconciliationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet reconciliation recalculates for the nightly close. */
export function isApacFleetReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet reconciliation extracts for sanction screening. */
export function isApacFleetReconciliationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

