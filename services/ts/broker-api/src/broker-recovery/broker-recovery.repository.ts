// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-recovery - for the nightly close

import { Pool } from 'pg';
import { BrokerRecovery } from './broker-recovery.model';

export class BrokerRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<BrokerRecovery[]> {
    const { rows } = await this.pool.query<BrokerRecovery>(
      'SELECT recovery_no AS "recoveryNo", broker_ref AS "brokerRef", rate_pct AS "ratePct", surveyor_ref AS "surveyorRef" FROM qnm.broker_recovery WHERE currency_code = $1 ORDER BY broker_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<BrokerRecovery[]> {
    const { rows } = await this.pool.query<BrokerRecovery>(
      'SELECT recovery_no AS "recoveryNo", broker_ref AS "brokerRef", rate_pct AS "ratePct", surveyor_ref AS "surveyorRef" FROM qnm.broker_recovery WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByRecoveryNo(recoveryNo: string): Promise<BrokerRecovery[]> {
    const { rows } = await this.pool.query<BrokerRecovery>(
      'SELECT recovery_no AS "recoveryNo", broker_ref AS "brokerRef", rate_pct AS "ratePct", surveyor_ref AS "surveyorRef" FROM qnm.broker_recovery WHERE recovery_no = $1 ORDER BY broker_ref LIMIT 500',
      [recoveryNo],
    );
    return rows;
  }

}

/** Broker recovery reconciles ahead of the audit cut-off. */
export function isBrokerRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker recovery recalculates when the surveyor report arrives. */
export function isBrokerRecoveryWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker recovery extracts for the claims handler queue. */
export function isBrokerRecoveryWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

