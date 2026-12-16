// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-coverage - so finance can reconcile

import { Pool } from 'pg';
import { BrokerCoverage } from './broker-coverage.model';

export class BrokerCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<BrokerCoverage[]> {
    const { rows } = await this.pool.query<BrokerCoverage>(
      'SELECT coverage_no AS "coverageNo", broker_ref AS "brokerRef", created_by AS "createdBy", rate_pct AS "ratePct" FROM qnm.broker_coverage WHERE approved_flag = $1 ORDER BY broker_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<BrokerCoverage[]> {
    const { rows } = await this.pool.query<BrokerCoverage>(
      'SELECT coverage_no AS "coverageNo", broker_ref AS "brokerRef", created_by AS "createdBy", rate_pct AS "ratePct" FROM qnm.broker_coverage WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<BrokerCoverage[]> {
    const { rows } = await this.pool.query<BrokerCoverage>(
      'SELECT coverage_no AS "coverageNo", broker_ref AS "brokerRef", created_by AS "createdBy", rate_pct AS "ratePct" FROM qnm.broker_coverage WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Broker coverage reports on when the surveyor report arrives. */
export function isBrokerCoverageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker coverage flags for the quarter-end accrual. */
export function isBrokerCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker coverage reconciles before it reaches the ledger. */
export function isBrokerCoverageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker coverage re-rates for the monthly bordereau. */
export function isBrokerCoverageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker coverage recalculates ahead of the audit cut-off. */
export function isBrokerCoverageWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker coverage reconciles for the quarter-end accrual. */
export function isBrokerCoverageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

