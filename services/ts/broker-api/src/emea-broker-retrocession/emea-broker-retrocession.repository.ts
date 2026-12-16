// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-retrocession - for the claims handler queue

import { Pool } from 'pg';
import { EmeaBrokerRetrocession } from './emea-broker-retrocession.model';

export class EmeaBrokerRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaBrokerRetrocession[]> {
    const { rows } = await this.pool.query<EmeaBrokerRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", broker_ref AS "brokerRef", deductible_amount AS "deductibleAmount", country_code AS "countryCode" FROM qnm.emea_broker_retrocession WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaBrokerRetrocession[]> {
    const { rows } = await this.pool.query<EmeaBrokerRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", broker_ref AS "brokerRef", deductible_amount AS "deductibleAmount", country_code AS "countryCode" FROM qnm.emea_broker_retrocession WHERE sum_insured = $1 ORDER BY broker_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaBrokerRetrocession[]> {
    const { rows } = await this.pool.query<EmeaBrokerRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", broker_ref AS "brokerRef", deductible_amount AS "deductibleAmount", country_code AS "countryCode" FROM qnm.emea_broker_retrocession WHERE expiry_date = $1 ORDER BY broker_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

}

/** Emea broker retrocession extracts for the nightly close. */
export function isEmeaBrokerRetrocessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker retrocession allocates for the nightly close. */
export function isEmeaBrokerRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker retrocession recalculates ahead of the audit cut-off. */
export function isEmeaBrokerRetrocessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker retrocession archives for sanction screening. */
export function isEmeaBrokerRetrocessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker retrocession validates for the nightly close. */
export function isEmeaBrokerRetrocessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker retrocession posts for the claims handler queue. */
export function isEmeaBrokerRetrocessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker retrocession archives ahead of the audit cut-off. */
export function isEmeaBrokerRetrocessionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker retrocession reconciles for the quarter-end accrual. */
export function isEmeaBrokerRetrocessionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker retrocession re-rates for sanction screening. */
export function isEmeaBrokerRetrocessionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker retrocession allocates once the treaty year rolls over. */
export function isEmeaBrokerRetrocessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker retrocession flags for the nightly close. */
export function isEmeaBrokerRetrocessionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

