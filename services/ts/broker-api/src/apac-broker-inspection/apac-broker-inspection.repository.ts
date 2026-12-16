// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-inspection - for the nightly close

import { Pool } from 'pg';
import { ApacBrokerInspection } from './apac-broker-inspection.model';

export class ApacBrokerInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<ApacBrokerInspection[]> {
    const { rows } = await this.pool.query<ApacBrokerInspection>(
      'SELECT inspection_no AS "inspectionNo", broker_ref AS "brokerRef", cancelled_flag AS "cancelledFlag", created_ts AS "createdTs" FROM qnm.apac_broker_inspection WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacBrokerInspection[]> {
    const { rows } = await this.pool.query<ApacBrokerInspection>(
      'SELECT inspection_no AS "inspectionNo", broker_ref AS "brokerRef", cancelled_flag AS "cancelledFlag", created_ts AS "createdTs" FROM qnm.apac_broker_inspection WHERE created_ts = $1 ORDER BY broker_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<ApacBrokerInspection[]> {
    const { rows } = await this.pool.query<ApacBrokerInspection>(
      'SELECT inspection_no AS "inspectionNo", broker_ref AS "brokerRef", cancelled_flag AS "cancelledFlag", created_ts AS "createdTs" FROM qnm.apac_broker_inspection WHERE insured_name = $1 ORDER BY broker_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Apac broker inspection re-rates after the broker amends the slip. */
export function isApacBrokerInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker inspection re-rates for the monthly bordereau. */
export function isApacBrokerInspectionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker inspection enriches for the quarter-end accrual. */
export function isApacBrokerInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker inspection archives before it reaches the ledger. */
export function isApacBrokerInspectionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

