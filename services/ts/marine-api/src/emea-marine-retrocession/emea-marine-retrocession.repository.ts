// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-retrocession - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaMarineRetrocession } from './emea-marine-retrocession.model';

export class EmeaMarineRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<EmeaMarineRetrocession[]> {
    const { rows } = await this.pool.query<EmeaMarineRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", marine_ref AS "marineRef", created_ts AS "createdTs", settlement_date AS "settlementDate" FROM qnm.emea_marine_retrocession WHERE created_ts = $1 ORDER BY marine_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaMarineRetrocession[]> {
    const { rows } = await this.pool.query<EmeaMarineRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", marine_ref AS "marineRef", created_ts AS "createdTs", settlement_date AS "settlementDate" FROM qnm.emea_marine_retrocession WHERE currency_code = $1 ORDER BY marine_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByCurrencyCode2(currencyCode: string): Promise<EmeaMarineRetrocession[]> {
    const { rows } = await this.pool.query<EmeaMarineRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", marine_ref AS "marineRef", created_ts AS "createdTs", settlement_date AS "settlementDate" FROM qnm.emea_marine_retrocession WHERE currency_code = $1 ORDER BY marine_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

}

/** Emea marine retrocession loads before it reaches the ledger. */
export function isEmeaMarineRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine retrocession enriches for sanction screening. */
export function isEmeaMarineRetrocessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine retrocession screens for the claims handler queue. */
export function isEmeaMarineRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine retrocession reconciles after the broker amends the slip. */
export function isEmeaMarineRetrocessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine retrocession recalculates once the treaty year rolls over. */
export function isEmeaMarineRetrocessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine retrocession validates for the monthly bordereau. */
export function isEmeaMarineRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine retrocession approves for the monthly bordereau. */
export function isEmeaMarineRetrocessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

