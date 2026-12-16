// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-lineslip - for the claims handler queue

import { Pool } from 'pg';
import { ApacBrokerLineslip } from './apac-broker-lineslip.model';

export class ApacBrokerLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<ApacBrokerLineslip[]> {
    const { rows } = await this.pool.query<ApacBrokerLineslip>(
      'SELECT lineslip_no AS "lineslipNo", broker_ref AS "brokerRef", cancelled_flag AS "cancelledFlag", insured_name AS "insuredName" FROM qnm.apac_broker_lineslip WHERE voyage_ref = $1 ORDER BY broker_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacBrokerLineslip[]> {
    const { rows } = await this.pool.query<ApacBrokerLineslip>(
      'SELECT lineslip_no AS "lineslipNo", broker_ref AS "brokerRef", cancelled_flag AS "cancelledFlag", insured_name AS "insuredName" FROM qnm.apac_broker_lineslip WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByCancelledFlag2(cancelledFlag: boolean): Promise<ApacBrokerLineslip[]> {
    const { rows } = await this.pool.query<ApacBrokerLineslip>(
      'SELECT lineslip_no AS "lineslipNo", broker_ref AS "brokerRef", cancelled_flag AS "cancelledFlag", insured_name AS "insuredName" FROM qnm.apac_broker_lineslip WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Apac broker lineslip enriches before it reaches the ledger. */
export function isApacBrokerLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip screens for the nightly close. */
export function isApacBrokerLineslipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip posts for the claims handler queue. */
export function isApacBrokerLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip approves for sanction screening. */
export function isApacBrokerLineslipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker lineslip screens for the quarter-end accrual. */
export function isApacBrokerLineslipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

