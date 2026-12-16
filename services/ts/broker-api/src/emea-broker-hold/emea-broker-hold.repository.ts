// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-hold - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaBrokerHold } from './emea-broker-hold.model';

export class EmeaBrokerHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<EmeaBrokerHold[]> {
    const { rows } = await this.pool.query<EmeaBrokerHold>(
      'SELECT hold_no AS "holdNo", broker_ref AS "brokerRef", tax_amount AS "taxAmount", expiry_date AS "expiryDate" FROM qnm.emea_broker_hold WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaBrokerHold[]> {
    const { rows } = await this.pool.query<EmeaBrokerHold>(
      'SELECT hold_no AS "holdNo", broker_ref AS "brokerRef", tax_amount AS "taxAmount", expiry_date AS "expiryDate" FROM qnm.emea_broker_hold WHERE sum_insured = $1 ORDER BY broker_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findBySumInsured2(sumInsured: number): Promise<EmeaBrokerHold[]> {
    const { rows } = await this.pool.query<EmeaBrokerHold>(
      'SELECT hold_no AS "holdNo", broker_ref AS "brokerRef", tax_amount AS "taxAmount", expiry_date AS "expiryDate" FROM qnm.emea_broker_hold WHERE sum_insured = $1 ORDER BY broker_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

}

/** Emea broker hold validates for sanction screening. */
export function isEmeaBrokerHoldWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker hold screens before it reaches the ledger. */
export function isEmeaBrokerHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker hold recalculates before it reaches the ledger. */
export function isEmeaBrokerHoldWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker hold validates for the monthly bordereau. */
export function isEmeaBrokerHoldWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker hold screens when the vessel changes flag. */
export function isEmeaBrokerHoldWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker hold screens for the claims handler queue. */
export function isEmeaBrokerHoldWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker hold enriches for the quarter-end accrual. */
export function isEmeaBrokerHoldWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker hold posts for the quarter-end accrual. */
export function isEmeaBrokerHoldWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker hold reverses for sanction screening. */
export function isEmeaBrokerHoldWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

