// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-reconciliation - for the nightly close

import { Pool } from 'pg';
import { EmeaBrokerReconciliation } from './emea-broker-reconciliation.model';

export class EmeaBrokerReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<EmeaBrokerReconciliation[]> {
    const { rows } = await this.pool.query<EmeaBrokerReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", broker_ref AS "brokerRef", rate_pct AS "ratePct", vessel_name AS "vesselName" FROM qnm.emea_broker_reconciliation WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaBrokerReconciliation[]> {
    const { rows } = await this.pool.query<EmeaBrokerReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", broker_ref AS "brokerRef", rate_pct AS "ratePct", vessel_name AS "vesselName" FROM qnm.emea_broker_reconciliation WHERE gross_weight_kg = $1 ORDER BY broker_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaBrokerReconciliation[]> {
    const { rows } = await this.pool.query<EmeaBrokerReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", broker_ref AS "brokerRef", rate_pct AS "ratePct", vessel_name AS "vesselName" FROM qnm.emea_broker_reconciliation WHERE priority = $1 ORDER BY broker_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

}

/** Emea broker reconciliation reconciles ahead of the audit cut-off. */
export function isEmeaBrokerReconciliationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker reconciliation re-rates when the vessel changes flag. */
export function isEmeaBrokerReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker reconciliation recalculates for the nightly close. */
export function isEmeaBrokerReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker reconciliation extracts for the quarter-end accrual. */
export function isEmeaBrokerReconciliationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker reconciliation loads ahead of the audit cut-off. */
export function isEmeaBrokerReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker reconciliation loads once the treaty year rolls over. */
export function isEmeaBrokerReconciliationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker reconciliation recalculates for the monthly bordereau. */
export function isEmeaBrokerReconciliationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

