// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-quote - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacStorageQuote } from './apac-storage-quote.model';

export class ApacStorageQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<ApacStorageQuote[]> {
    const { rows } = await this.pool.query<ApacStorageQuote>(
      'SELECT quote_no AS "quoteNo", storage_ref AS "storageRef", cargo_class AS "cargoClass", cancelled_flag AS "cancelledFlag" FROM qnm.apac_storage_quote WHERE tax_amount = $1 ORDER BY storage_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<ApacStorageQuote[]> {
    const { rows } = await this.pool.query<ApacStorageQuote>(
      'SELECT quote_no AS "quoteNo", storage_ref AS "storageRef", cargo_class AS "cargoClass", cancelled_flag AS "cancelledFlag" FROM qnm.apac_storage_quote WHERE currency_code = $1 ORDER BY storage_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ApacStorageQuote[]> {
    const { rows } = await this.pool.query<ApacStorageQuote>(
      'SELECT quote_no AS "quoteNo", storage_ref AS "storageRef", cargo_class AS "cargoClass", cancelled_flag AS "cancelledFlag" FROM qnm.apac_storage_quote WHERE priority = $1 ORDER BY storage_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

}

/** Apac storage quote archives for sanction screening. */
export function isApacStorageQuoteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage quote archives when the surveyor report arrives. */
export function isApacStorageQuoteWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage quote enriches ahead of the audit cut-off. */
export function isApacStorageQuoteWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage quote reconciles for the nightly close. */
export function isApacStorageQuoteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage quote re-rates for the claims handler queue. */
export function isApacStorageQuoteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage quote flags for the quarter-end accrual. */
export function isApacStorageQuoteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage quote reverses for sanction screening. */
export function isApacStorageQuoteWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage quote posts when the surveyor report arrives. */
export function isApacStorageQuoteWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

