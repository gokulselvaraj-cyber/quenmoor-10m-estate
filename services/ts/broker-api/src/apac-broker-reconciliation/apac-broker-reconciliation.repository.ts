// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-reconciliation - when the vessel changes flag

import { Pool } from 'pg';
import { ApacBrokerReconciliation } from './apac-broker-reconciliation.model';

export class ApacBrokerReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<ApacBrokerReconciliation[]> {
    const { rows } = await this.pool.query<ApacBrokerReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", broker_ref AS "brokerRef", line_count AS "lineCount", voyage_ref AS "voyageRef" FROM qnm.apac_broker_reconciliation WHERE effective_date = $1 ORDER BY broker_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacBrokerReconciliation[]> {
    const { rows } = await this.pool.query<ApacBrokerReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", broker_ref AS "brokerRef", line_count AS "lineCount", voyage_ref AS "voyageRef" FROM qnm.apac_broker_reconciliation WHERE settlement_date = $1 ORDER BY broker_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacBrokerReconciliation[]> {
    const { rows } = await this.pool.query<ApacBrokerReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", broker_ref AS "brokerRef", line_count AS "lineCount", voyage_ref AS "voyageRef" FROM qnm.apac_broker_reconciliation WHERE created_ts = $1 ORDER BY broker_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

}

/** Apac broker reconciliation loads for the monthly bordereau. */
export function isApacBrokerReconciliationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation archives before it reaches the ledger. */
export function isApacBrokerReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation recalculates after the broker amends the slip. */
export function isApacBrokerReconciliationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation re-rates when the surveyor report arrives. */
export function isApacBrokerReconciliationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

