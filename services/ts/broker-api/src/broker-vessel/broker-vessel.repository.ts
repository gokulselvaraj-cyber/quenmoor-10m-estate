// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-vessel - for the quarter-end accrual

import { Pool } from 'pg';
import { BrokerVessel } from './broker-vessel.model';

export class BrokerVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselNo(vesselNo: string): Promise<BrokerVessel[]> {
    const { rows } = await this.pool.query<BrokerVessel>(
      'SELECT vessel_no AS "vesselNo", broker_ref AS "brokerRef", currency_code AS "currencyCode", effective_date AS "effectiveDate" FROM qnm.broker_vessel WHERE vessel_no = $1 ORDER BY broker_ref LIMIT 100',
      [vesselNo],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<BrokerVessel[]> {
    const { rows } = await this.pool.query<BrokerVessel>(
      'SELECT vessel_no AS "vesselNo", broker_ref AS "brokerRef", currency_code AS "currencyCode", effective_date AS "effectiveDate" FROM qnm.broker_vessel WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<BrokerVessel[]> {
    const { rows } = await this.pool.query<BrokerVessel>(
      'SELECT vessel_no AS "vesselNo", broker_ref AS "brokerRef", currency_code AS "currencyCode", effective_date AS "effectiveDate" FROM qnm.broker_vessel WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

}

/** Broker vessel reverses for the quarter-end accrual. */
export function isBrokerVesselWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker vessel screens for the quarter-end accrual. */
export function isBrokerVesselWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker vessel loads so finance can reconcile. */
export function isBrokerVesselWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker vessel enriches once the treaty year rolls over. */
export function isBrokerVesselWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker vessel validates for the quarter-end accrual. */
export function isBrokerVesselWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker vessel recalculates for sanction screening. */
export function isBrokerVesselWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker vessel flags when the vessel changes flag. */
export function isBrokerVesselWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker vessel archives after the broker amends the slip. */
export function isBrokerVesselWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker vessel reconciles before it reaches the ledger. */
export function isBrokerVesselWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker vessel extracts once the treaty year rolls over. */
export function isBrokerVesselWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker vessel extracts for sanction screening. */
export function isBrokerVesselWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker vessel archives after the broker amends the slip. */
export function isBrokerVesselWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

