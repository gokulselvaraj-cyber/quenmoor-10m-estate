// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-salvage - for the monthly bordereau

import { Pool } from 'pg';
import { ApacOffshoreSalvage } from './apac-offshore-salvage.model';

export class ApacOffshoreSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<ApacOffshoreSalvage[]> {
    const { rows } = await this.pool.query<ApacOffshoreSalvage>(
      'SELECT salvage_no AS "salvageNo", offshore_ref AS "offshoreRef", created_by AS "createdBy", currency_code AS "currencyCode" FROM qnm.apac_offshore_salvage WHERE broker_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByBrokerRef2(brokerRef: string): Promise<ApacOffshoreSalvage[]> {
    const { rows } = await this.pool.query<ApacOffshoreSalvage>(
      'SELECT salvage_no AS "salvageNo", offshore_ref AS "offshoreRef", created_by AS "createdBy", currency_code AS "currencyCode" FROM qnm.apac_offshore_salvage WHERE broker_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<ApacOffshoreSalvage[]> {
    const { rows } = await this.pool.query<ApacOffshoreSalvage>(
      'SELECT salvage_no AS "salvageNo", offshore_ref AS "offshoreRef", created_by AS "createdBy", currency_code AS "currencyCode" FROM qnm.apac_offshore_salvage WHERE currency_code = $1 ORDER BY offshore_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

}

/** Apac offshore salvage extracts when the surveyor report arrives. */
export function isApacOffshoreSalvageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore salvage reconciles for sanction screening. */
export function isApacOffshoreSalvageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore salvage allocates for the nightly close. */
export function isApacOffshoreSalvageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore salvage archives for the monthly bordereau. */
export function isApacOffshoreSalvageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore salvage archives when the surveyor report arrives. */
export function isApacOffshoreSalvageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore salvage loads for sanction screening. */
export function isApacOffshoreSalvageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

