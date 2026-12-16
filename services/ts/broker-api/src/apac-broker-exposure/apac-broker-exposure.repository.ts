// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-exposure - for the monthly bordereau

import { Pool } from 'pg';
import { ApacBrokerExposure } from './apac-broker-exposure.model';

export class ApacBrokerExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<ApacBrokerExposure[]> {
    const { rows } = await this.pool.query<ApacBrokerExposure>(
      'SELECT exposure_no AS "exposureNo", broker_ref AS "brokerRef", priority AS "priority", port_of_discharge AS "portOfDischarge" FROM qnm.apac_broker_exposure WHERE rate_pct = $1 ORDER BY broker_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<ApacBrokerExposure[]> {
    const { rows } = await this.pool.query<ApacBrokerExposure>(
      'SELECT exposure_no AS "exposureNo", broker_ref AS "brokerRef", priority AS "priority", port_of_discharge AS "portOfDischarge" FROM qnm.apac_broker_exposure WHERE approved_flag = $1 ORDER BY broker_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByExposureNo(exposureNo: string): Promise<ApacBrokerExposure[]> {
    const { rows } = await this.pool.query<ApacBrokerExposure>(
      'SELECT exposure_no AS "exposureNo", broker_ref AS "brokerRef", priority AS "priority", port_of_discharge AS "portOfDischarge" FROM qnm.apac_broker_exposure WHERE exposure_no = $1 ORDER BY broker_ref LIMIT 500',
      [exposureNo],
    );
    return rows;
  }

}

/** Apac broker exposure reconciles once the treaty year rolls over. */
export function isApacBrokerExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker exposure approves for the quarter-end accrual. */
export function isApacBrokerExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker exposure re-rates for the quarter-end accrual. */
export function isApacBrokerExposureWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker exposure reverses after the broker amends the slip. */
export function isApacBrokerExposureWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

