// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-reconciliation - for the claims handler queue

import { Pool } from 'pg';
import { BrokerReconciliation } from './broker-reconciliation.model';

export class BrokerReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<BrokerReconciliation[]> {
    const { rows } = await this.pool.query<BrokerReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", broker_ref AS "brokerRef", lien_flag AS "lienFlag", cancelled_flag AS "cancelledFlag" FROM qnm.broker_reconciliation WHERE rate_pct = $1 ORDER BY broker_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<BrokerReconciliation[]> {
    const { rows } = await this.pool.query<BrokerReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", broker_ref AS "brokerRef", lien_flag AS "lienFlag", cancelled_flag AS "cancelledFlag" FROM qnm.broker_reconciliation WHERE updated_ts = $1 ORDER BY broker_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<BrokerReconciliation[]> {
    const { rows } = await this.pool.query<BrokerReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", broker_ref AS "brokerRef", lien_flag AS "lienFlag", cancelled_flag AS "cancelledFlag" FROM qnm.broker_reconciliation WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Broker reconciliation validates before it reaches the ledger. */
export function isBrokerReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker reconciliation reverses ahead of the audit cut-off. */
export function isBrokerReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker reconciliation validates after the broker amends the slip. */
export function isBrokerReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker reconciliation reverses for the claims handler queue. */
export function isBrokerReconciliationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker reconciliation flags when the vessel changes flag. */
export function isBrokerReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker reconciliation reconciles for the quarter-end accrual. */
export function isBrokerReconciliationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker reconciliation reconciles for the quarter-end accrual. */
export function isBrokerReconciliationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker reconciliation allocates for the monthly bordereau. */
export function isBrokerReconciliationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker reconciliation validates for sanction screening. */
export function isBrokerReconciliationWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

