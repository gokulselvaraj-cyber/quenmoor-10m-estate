// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-reconciliation - ahead of the audit cut-off

import { Pool } from 'pg';
import { FleetReconciliation } from './fleet-reconciliation.model';

export class FleetReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<FleetReconciliation[]> {
    const { rows } = await this.pool.query<FleetReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", insured_name AS "insuredName" FROM qnm.fleet_reconciliation WHERE cancelled_flag = $1 ORDER BY fleet_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<FleetReconciliation[]> {
    const { rows } = await this.pool.query<FleetReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", insured_name AS "insuredName" FROM qnm.fleet_reconciliation WHERE currency_code = $1 ORDER BY fleet_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByCurrencyCode2(currencyCode: string): Promise<FleetReconciliation[]> {
    const { rows } = await this.pool.query<FleetReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", insured_name AS "insuredName" FROM qnm.fleet_reconciliation WHERE currency_code = $1 ORDER BY fleet_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

}

/** Fleet reconciliation reconciles for the quarter-end accrual. */
export function isFleetReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation loads when the surveyor report arrives. */
export function isFleetReconciliationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation re-rates for the quarter-end accrual. */
export function isFleetReconciliationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation re-rates for the quarter-end accrual. */
export function isFleetReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation flags when the surveyor report arrives. */
export function isFleetReconciliationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

