// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-peril - after the broker amends the slip

import { Pool } from 'pg';
import { BrokerPeril } from './broker-peril.model';

export class BrokerPerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<BrokerPeril[]> {
    const { rows } = await this.pool.query<BrokerPeril>(
      'SELECT peril_no AS "perilNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", port_of_discharge AS "portOfDischarge" FROM qnm.broker_peril WHERE rate_pct = $1 ORDER BY broker_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<BrokerPeril[]> {
    const { rows } = await this.pool.query<BrokerPeril>(
      'SELECT peril_no AS "perilNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", port_of_discharge AS "portOfDischarge" FROM qnm.broker_peril WHERE voyage_ref = $1 ORDER BY broker_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<BrokerPeril[]> {
    const { rows } = await this.pool.query<BrokerPeril>(
      'SELECT peril_no AS "perilNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", port_of_discharge AS "portOfDischarge" FROM qnm.broker_peril WHERE insured_name = $1 ORDER BY broker_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Broker peril extracts after the broker amends the slip. */
export function isBrokerPerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker peril archives after the broker amends the slip. */
export function isBrokerPerilWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker peril extracts for sanction screening. */
export function isBrokerPerilWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker peril flags when the vessel changes flag. */
export function isBrokerPerilWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker peril validates after the broker amends the slip. */
export function isBrokerPerilWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker peril reconciles when the surveyor report arrives. */
export function isBrokerPerilWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker peril flags when the vessel changes flag. */
export function isBrokerPerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker peril enriches ahead of the audit cut-off. */
export function isBrokerPerilWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker peril recalculates when the vessel changes flag. */
export function isBrokerPerilWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker peril flags when the surveyor report arrives. */
export function isBrokerPerilWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

