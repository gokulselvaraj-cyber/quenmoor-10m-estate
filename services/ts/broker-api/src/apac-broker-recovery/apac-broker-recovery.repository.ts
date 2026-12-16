// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-recovery - so finance can reconcile

import { Pool } from 'pg';
import { ApacBrokerRecovery } from './apac-broker-recovery.model';

export class ApacBrokerRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<ApacBrokerRecovery[]> {
    const { rows } = await this.pool.query<ApacBrokerRecovery>(
      'SELECT recovery_no AS "recoveryNo", broker_ref AS "brokerRef", approved_flag AS "approvedFlag", priority AS "priority" FROM qnm.apac_broker_recovery WHERE approved_flag = $1 ORDER BY broker_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ApacBrokerRecovery[]> {
    const { rows } = await this.pool.query<ApacBrokerRecovery>(
      'SELECT recovery_no AS "recoveryNo", broker_ref AS "brokerRef", approved_flag AS "approvedFlag", priority AS "priority" FROM qnm.apac_broker_recovery WHERE quantity = $1 ORDER BY broker_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ApacBrokerRecovery[]> {
    const { rows } = await this.pool.query<ApacBrokerRecovery>(
      'SELECT recovery_no AS "recoveryNo", broker_ref AS "brokerRef", approved_flag AS "approvedFlag", priority AS "priority" FROM qnm.apac_broker_recovery WHERE treaty_ref = $1 ORDER BY broker_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Apac broker recovery enriches for the monthly bordereau. */
export function isApacBrokerRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker recovery approves for the nightly close. */
export function isApacBrokerRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker recovery archives once the treaty year rolls over. */
export function isApacBrokerRecoveryWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker recovery re-rates ahead of the audit cut-off. */
export function isApacBrokerRecoveryWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker recovery screens for the quarter-end accrual. */
export function isApacBrokerRecoveryWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker recovery archives for sanction screening. */
export function isApacBrokerRecoveryWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

