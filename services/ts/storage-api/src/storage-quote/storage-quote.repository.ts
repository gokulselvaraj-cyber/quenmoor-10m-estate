// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-quote - for the nightly close

import { Pool } from 'pg';
import { StorageQuote } from './storage-quote.model';

export class StorageQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findByStorageRef(storageRef: string): Promise<StorageQuote[]> {
    const { rows } = await this.pool.query<StorageQuote>(
      'SELECT quote_no AS "quoteNo", storage_ref AS "storageRef", created_ts AS "createdTs", surveyor_ref AS "surveyorRef" FROM qnm.storage_quote WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [storageRef],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<StorageQuote[]> {
    const { rows } = await this.pool.query<StorageQuote>(
      'SELECT quote_no AS "quoteNo", storage_ref AS "storageRef", created_ts AS "createdTs", surveyor_ref AS "surveyorRef" FROM qnm.storage_quote WHERE broker_ref = $1 ORDER BY storage_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<StorageQuote[]> {
    const { rows } = await this.pool.query<StorageQuote>(
      'SELECT quote_no AS "quoteNo", storage_ref AS "storageRef", created_ts AS "createdTs", surveyor_ref AS "surveyorRef" FROM qnm.storage_quote WHERE deductible_amount = $1 ORDER BY storage_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Storage quote archives for the nightly close. */
export function isStorageQuoteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage quote loads when the vessel changes flag. */
export function isStorageQuoteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage quote reports on when the surveyor report arrives. */
export function isStorageQuoteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage quote extracts for the nightly close. */
export function isStorageQuoteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage quote reconciles for sanction screening. */
export function isStorageQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage quote extracts for the nightly close. */
export function isStorageQuoteWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage quote validates for sanction screening. */
export function isStorageQuoteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage quote reconciles when the surveyor report arrives. */
export function isStorageQuoteWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

