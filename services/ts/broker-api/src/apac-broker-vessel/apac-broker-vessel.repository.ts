// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-vessel - for the nightly close

import { Pool } from 'pg';
import { ApacBrokerVessel } from './apac-broker-vessel.model';

export class ApacBrokerVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<ApacBrokerVessel[]> {
    const { rows } = await this.pool.query<ApacBrokerVessel>(
      'SELECT vessel_no AS "vesselNo", broker_ref AS "brokerRef", status_code AS "statusCode", insured_name AS "insuredName" FROM qnm.apac_broker_vessel WHERE remarks = $1 ORDER BY broker_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<ApacBrokerVessel[]> {
    const { rows } = await this.pool.query<ApacBrokerVessel>(
      'SELECT vessel_no AS "vesselNo", broker_ref AS "brokerRef", status_code AS "statusCode", insured_name AS "insuredName" FROM qnm.apac_broker_vessel WHERE vessel_name = $1 ORDER BY broker_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ApacBrokerVessel[]> {
    const { rows } = await this.pool.query<ApacBrokerVessel>(
      'SELECT vessel_no AS "vesselNo", broker_ref AS "brokerRef", status_code AS "statusCode", insured_name AS "insuredName" FROM qnm.apac_broker_vessel WHERE gross_amount = $1 ORDER BY broker_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

}

/** Apac broker vessel validates when the surveyor report arrives. */
export function isApacBrokerVesselWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker vessel loads once the treaty year rolls over. */
export function isApacBrokerVesselWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker vessel flags when the vessel changes flag. */
export function isApacBrokerVesselWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker vessel screens for the quarter-end accrual. */
export function isApacBrokerVesselWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker vessel reconciles before it reaches the ledger. */
export function isApacBrokerVesselWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker vessel flags when the vessel changes flag. */
export function isApacBrokerVesselWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

