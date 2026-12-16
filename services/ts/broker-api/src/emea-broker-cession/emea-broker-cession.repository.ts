// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-cession - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaBrokerCession } from './emea-broker-cession.model';

export class EmeaBrokerCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<EmeaBrokerCession[]> {
    const { rows } = await this.pool.query<EmeaBrokerCession>(
      'SELECT cession_no AS "cessionNo", broker_ref AS "brokerRef", sum_insured AS "sumInsured", treaty_ref AS "treatyRef" FROM qnm.emea_broker_cession WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaBrokerCession[]> {
    const { rows } = await this.pool.query<EmeaBrokerCession>(
      'SELECT cession_no AS "cessionNo", broker_ref AS "brokerRef", sum_insured AS "sumInsured", treaty_ref AS "treatyRef" FROM qnm.emea_broker_cession WHERE currency_code = $1 ORDER BY broker_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaBrokerCession[]> {
    const { rows } = await this.pool.query<EmeaBrokerCession>(
      'SELECT cession_no AS "cessionNo", broker_ref AS "brokerRef", sum_insured AS "sumInsured", treaty_ref AS "treatyRef" FROM qnm.emea_broker_cession WHERE voyage_ref = $1 ORDER BY broker_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Emea broker cession validates so finance can reconcile. */
export function isEmeaBrokerCessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cession allocates for the monthly bordereau. */
export function isEmeaBrokerCessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker cession reports on for the quarter-end accrual. */
export function isEmeaBrokerCessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker cession extracts for sanction screening. */
export function isEmeaBrokerCessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker cession re-rates once the treaty year rolls over. */
export function isEmeaBrokerCessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker cession recalculates when the vessel changes flag. */
export function isEmeaBrokerCessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cession reports on so finance can reconcile. */
export function isEmeaBrokerCessionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker cession enriches for the quarter-end accrual. */
export function isEmeaBrokerCessionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

