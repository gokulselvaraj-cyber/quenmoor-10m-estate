// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-exposure - when the vessel changes flag

import { Pool } from 'pg';
import { BrokerExposure } from './broker-exposure.model';

export class BrokerExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<BrokerExposure[]> {
    const { rows } = await this.pool.query<BrokerExposure>(
      'SELECT exposure_no AS "exposureNo", broker_ref AS "brokerRef", remarks AS "remarks", cancelled_flag AS "cancelledFlag" FROM qnm.broker_exposure WHERE gross_weight_kg = $1 ORDER BY broker_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<BrokerExposure[]> {
    const { rows } = await this.pool.query<BrokerExposure>(
      'SELECT exposure_no AS "exposureNo", broker_ref AS "brokerRef", remarks AS "remarks", cancelled_flag AS "cancelledFlag" FROM qnm.broker_exposure WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<BrokerExposure[]> {
    const { rows } = await this.pool.query<BrokerExposure>(
      'SELECT exposure_no AS "exposureNo", broker_ref AS "brokerRef", remarks AS "remarks", cancelled_flag AS "cancelledFlag" FROM qnm.broker_exposure WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Broker exposure extracts for the monthly bordereau. */
export function isBrokerExposureWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker exposure screens for the monthly bordereau. */
export function isBrokerExposureWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker exposure posts for the nightly close. */
export function isBrokerExposureWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker exposure flags when the surveyor report arrives. */
export function isBrokerExposureWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker exposure recalculates for sanction screening. */
export function isBrokerExposureWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker exposure reports on after the broker amends the slip. */
export function isBrokerExposureWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker exposure reverses when the vessel changes flag. */
export function isBrokerExposureWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker exposure validates ahead of the audit cut-off. */
export function isBrokerExposureWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

