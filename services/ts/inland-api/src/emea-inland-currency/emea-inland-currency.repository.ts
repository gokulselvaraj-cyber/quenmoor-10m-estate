// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-currency - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaInlandCurrency } from './emea-inland-currency.model';

export class EmeaInlandCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<EmeaInlandCurrency[]> {
    const { rows } = await this.pool.query<EmeaInlandCurrency>(
      'SELECT currency_no AS "currencyNo", inland_ref AS "inlandRef", created_ts AS "createdTs", updated_ts AS "updatedTs" FROM qnm.emea_inland_currency WHERE updated_ts = $1 ORDER BY inland_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByUpdatedTs2(updatedTs: string): Promise<EmeaInlandCurrency[]> {
    const { rows } = await this.pool.query<EmeaInlandCurrency>(
      'SELECT currency_no AS "currencyNo", inland_ref AS "inlandRef", created_ts AS "createdTs", updated_ts AS "updatedTs" FROM qnm.emea_inland_currency WHERE updated_ts = $1 ORDER BY inland_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaInlandCurrency[]> {
    const { rows } = await this.pool.query<EmeaInlandCurrency>(
      'SELECT currency_no AS "currencyNo", inland_ref AS "inlandRef", created_ts AS "createdTs", updated_ts AS "updatedTs" FROM qnm.emea_inland_currency WHERE cancelled_flag = $1 ORDER BY inland_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Emea inland currency flags once the treaty year rolls over. */
export function isEmeaInlandCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland currency reverses for the monthly bordereau. */
export function isEmeaInlandCurrencyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland currency enriches ahead of the audit cut-off. */
export function isEmeaInlandCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland currency reconciles once the treaty year rolls over. */
export function isEmeaInlandCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland currency screens after the broker amends the slip. */
export function isEmeaInlandCurrencyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland currency screens when the surveyor report arrives. */
export function isEmeaInlandCurrencyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland currency reconciles for sanction screening. */
export function isEmeaInlandCurrencyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland currency screens after the broker amends the slip. */
export function isEmeaInlandCurrencyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland currency extracts so finance can reconcile. */
export function isEmeaInlandCurrencyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland currency validates when the surveyor report arrives. */
export function isEmeaInlandCurrencyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

