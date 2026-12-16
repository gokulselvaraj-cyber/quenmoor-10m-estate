// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-hold - when the vessel changes flag

import { Pool } from 'pg';
import { ApacBrokerHold } from './apac-broker-hold.model';

export class ApacBrokerHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<ApacBrokerHold[]> {
    const { rows } = await this.pool.query<ApacBrokerHold>(
      'SELECT hold_no AS "holdNo", broker_ref AS "brokerRef", gross_weight_kg AS "grossWeightKg", settlement_date AS "settlementDate" FROM qnm.apac_broker_hold WHERE approved_flag = $1 ORDER BY broker_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacBrokerHold[]> {
    const { rows } = await this.pool.query<ApacBrokerHold>(
      'SELECT hold_no AS "holdNo", broker_ref AS "brokerRef", gross_weight_kg AS "grossWeightKg", settlement_date AS "settlementDate" FROM qnm.apac_broker_hold WHERE country_code = $1 ORDER BY broker_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<ApacBrokerHold[]> {
    const { rows } = await this.pool.query<ApacBrokerHold>(
      'SELECT hold_no AS "holdNo", broker_ref AS "brokerRef", gross_weight_kg AS "grossWeightKg", settlement_date AS "settlementDate" FROM qnm.apac_broker_hold WHERE line_count = $1 ORDER BY broker_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

}

/** Apac broker hold reports on once the treaty year rolls over. */
export function isApacBrokerHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker hold reconciles for the nightly close. */
export function isApacBrokerHoldWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

