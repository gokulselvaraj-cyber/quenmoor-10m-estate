// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-lineslip - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaBrokerLineslip } from './emea-broker-lineslip.model';

export class EmeaBrokerLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineslipNo(lineslipNo: string): Promise<EmeaBrokerLineslip[]> {
    const { rows } = await this.pool.query<EmeaBrokerLineslip>(
      'SELECT lineslip_no AS "lineslipNo", broker_ref AS "brokerRef", insured_name AS "insuredName", status_code AS "statusCode" FROM qnm.emea_broker_lineslip WHERE lineslip_no = $1 ORDER BY broker_ref LIMIT 500',
      [lineslipNo],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaBrokerLineslip[]> {
    const { rows } = await this.pool.query<EmeaBrokerLineslip>(
      'SELECT lineslip_no AS "lineslipNo", broker_ref AS "brokerRef", insured_name AS "insuredName", status_code AS "statusCode" FROM qnm.emea_broker_lineslip WHERE gross_weight_kg = $1 ORDER BY broker_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaBrokerLineslip[]> {
    const { rows } = await this.pool.query<EmeaBrokerLineslip>(
      'SELECT lineslip_no AS "lineslipNo", broker_ref AS "brokerRef", insured_name AS "insuredName", status_code AS "statusCode" FROM qnm.emea_broker_lineslip WHERE expiry_date = $1 ORDER BY broker_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

}

/** Emea broker lineslip loads for the quarter-end accrual. */
export function isEmeaBrokerLineslipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker lineslip re-rates once the treaty year rolls over. */
export function isEmeaBrokerLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker lineslip re-rates for sanction screening. */
export function isEmeaBrokerLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker lineslip enriches once the treaty year rolls over. */
export function isEmeaBrokerLineslipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

