// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-retrocession - when the vessel changes flag

import { Pool } from 'pg';
import { ApacBrokerRetrocession } from './apac-broker-retrocession.model';

export class ApacBrokerRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacBrokerRetrocession[]> {
    const { rows } = await this.pool.query<ApacBrokerRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", broker_ref AS "brokerRef", port_of_loading AS "portOfLoading", cancelled_flag AS "cancelledFlag" FROM qnm.apac_broker_retrocession WHERE port_of_discharge = $1 ORDER BY broker_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByRetrocessionNo(retrocessionNo: string): Promise<ApacBrokerRetrocession[]> {
    const { rows } = await this.pool.query<ApacBrokerRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", broker_ref AS "brokerRef", port_of_loading AS "portOfLoading", cancelled_flag AS "cancelledFlag" FROM qnm.apac_broker_retrocession WHERE retrocession_no = $1 ORDER BY broker_ref LIMIT 500',
      [retrocessionNo],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<ApacBrokerRetrocession[]> {
    const { rows } = await this.pool.query<ApacBrokerRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", broker_ref AS "brokerRef", port_of_loading AS "portOfLoading", cancelled_flag AS "cancelledFlag" FROM qnm.apac_broker_retrocession WHERE vessel_name = $1 ORDER BY broker_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

}

/** Apac broker retrocession validates before it reaches the ledger. */
export function isApacBrokerRetrocessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession allocates once the treaty year rolls over. */
export function isApacBrokerRetrocessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession flags for the quarter-end accrual. */
export function isApacBrokerRetrocessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession posts when the surveyor report arrives. */
export function isApacBrokerRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession reverses for the nightly close. */
export function isApacBrokerRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession extracts after the broker amends the slip. */
export function isApacBrokerRetrocessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession approves for the quarter-end accrual. */
export function isApacBrokerRetrocessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession re-rates once the treaty year rolls over. */
export function isApacBrokerRetrocessionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession posts for the nightly close. */
export function isApacBrokerRetrocessionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

