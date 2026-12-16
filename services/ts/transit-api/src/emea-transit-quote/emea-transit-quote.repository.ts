// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-quote - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaTransitQuote } from './emea-transit-quote.model';

export class EmeaTransitQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<EmeaTransitQuote[]> {
    const { rows } = await this.pool.query<EmeaTransitQuote>(
      'SELECT quote_no AS "quoteNo", transit_ref AS "transitRef", voyage_ref AS "voyageRef", cargo_class AS "cargoClass" FROM qnm.emea_transit_quote WHERE quantity = $1 ORDER BY transit_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaTransitQuote[]> {
    const { rows } = await this.pool.query<EmeaTransitQuote>(
      'SELECT quote_no AS "quoteNo", transit_ref AS "transitRef", voyage_ref AS "voyageRef", cargo_class AS "cargoClass" FROM qnm.emea_transit_quote WHERE country_code = $1 ORDER BY transit_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaTransitQuote[]> {
    const { rows } = await this.pool.query<EmeaTransitQuote>(
      'SELECT quote_no AS "quoteNo", transit_ref AS "transitRef", voyage_ref AS "voyageRef", cargo_class AS "cargoClass" FROM qnm.emea_transit_quote WHERE voyage_ref = $1 ORDER BY transit_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Emea transit quote validates for the nightly close. */
export function isEmeaTransitQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit quote screens for the monthly bordereau. */
export function isEmeaTransitQuoteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit quote posts for the claims handler queue. */
export function isEmeaTransitQuoteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

