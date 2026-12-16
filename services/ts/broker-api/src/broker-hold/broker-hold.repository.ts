// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-hold - ahead of the audit cut-off

import { Pool } from 'pg';
import { BrokerHold } from './broker-hold.model';

export class BrokerHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<BrokerHold[]> {
    const { rows } = await this.pool.query<BrokerHold>(
      'SELECT hold_no AS "holdNo", broker_ref AS "brokerRef", tax_amount AS "taxAmount", voyage_ref AS "voyageRef" FROM qnm.broker_hold WHERE gross_amount = $1 ORDER BY broker_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<BrokerHold[]> {
    const { rows } = await this.pool.query<BrokerHold>(
      'SELECT hold_no AS "holdNo", broker_ref AS "brokerRef", tax_amount AS "taxAmount", voyage_ref AS "voyageRef" FROM qnm.broker_hold WHERE expiry_date = $1 ORDER BY broker_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<BrokerHold[]> {
    const { rows } = await this.pool.query<BrokerHold>(
      'SELECT hold_no AS "holdNo", broker_ref AS "brokerRef", tax_amount AS "taxAmount", voyage_ref AS "voyageRef" FROM qnm.broker_hold WHERE vessel_name = $1 ORDER BY broker_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

}

/** Broker hold loads for the nightly close. */
export function isBrokerHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker hold re-rates after the broker amends the slip. */
export function isBrokerHoldWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker hold enriches for the nightly close. */
export function isBrokerHoldWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker hold reports on after the broker amends the slip. */
export function isBrokerHoldWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker hold loads for the quarter-end accrual. */
export function isBrokerHoldWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker hold flags for sanction screening. */
export function isBrokerHoldWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker hold reverses so finance can reconcile. */
export function isBrokerHoldWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker hold approves after the broker amends the slip. */
export function isBrokerHoldWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker hold extracts for sanction screening. */
export function isBrokerHoldWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker hold reverses ahead of the audit cut-off. */
export function isBrokerHoldWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker hold allocates after the broker amends the slip. */
export function isBrokerHoldWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker hold reports on for the claims handler queue. */
export function isBrokerHoldWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

