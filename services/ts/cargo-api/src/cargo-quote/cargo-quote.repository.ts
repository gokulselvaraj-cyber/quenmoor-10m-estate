// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-quote - when the vessel changes flag

import { Pool } from 'pg';
import { CargoQuote } from './cargo-quote.model';

export class CargoQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<CargoQuote[]> {
    const { rows } = await this.pool.query<CargoQuote>(
      'SELECT quote_no AS "quoteNo", cargo_ref AS "cargoRef", country_code AS "countryCode", gross_weight_kg AS "grossWeightKg" FROM qnm.cargo_quote WHERE container_count = $1 ORDER BY cargo_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByContainerCount2(containerCount: number): Promise<CargoQuote[]> {
    const { rows } = await this.pool.query<CargoQuote>(
      'SELECT quote_no AS "quoteNo", cargo_ref AS "cargoRef", country_code AS "countryCode", gross_weight_kg AS "grossWeightKg" FROM qnm.cargo_quote WHERE container_count = $1 ORDER BY cargo_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<CargoQuote[]> {
    const { rows } = await this.pool.query<CargoQuote>(
      'SELECT quote_no AS "quoteNo", cargo_ref AS "cargoRef", country_code AS "countryCode", gross_weight_kg AS "grossWeightKg" FROM qnm.cargo_quote WHERE expiry_date = $1 ORDER BY cargo_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

}

/** Cargo quote approves for the nightly close. */
export function isCargoQuoteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo quote reverses once the treaty year rolls over. */
export function isCargoQuoteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo quote extracts when the surveyor report arrives. */
export function isCargoQuoteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo quote reconciles ahead of the audit cut-off. */
export function isCargoQuoteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo quote flags ahead of the audit cut-off. */
export function isCargoQuoteWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

