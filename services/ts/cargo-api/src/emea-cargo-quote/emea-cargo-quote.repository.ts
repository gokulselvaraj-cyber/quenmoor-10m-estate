// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-quote - for the claims handler queue

import { Pool } from 'pg';
import { EmeaCargoQuote } from './emea-cargo-quote.model';

export class EmeaCargoQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<EmeaCargoQuote[]> {
    const { rows } = await this.pool.query<EmeaCargoQuote>(
      'SELECT quote_no AS "quoteNo", cargo_ref AS "cargoRef", voyage_ref AS "voyageRef", rate_pct AS "ratePct" FROM qnm.emea_cargo_quote WHERE rate_pct = $1 ORDER BY cargo_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaCargoQuote[]> {
    const { rows } = await this.pool.query<EmeaCargoQuote>(
      'SELECT quote_no AS "quoteNo", cargo_ref AS "cargoRef", voyage_ref AS "voyageRef", rate_pct AS "ratePct" FROM qnm.emea_cargo_quote WHERE reserve_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaCargoQuote[]> {
    const { rows } = await this.pool.query<EmeaCargoQuote>(
      'SELECT quote_no AS "quoteNo", cargo_ref AS "cargoRef", voyage_ref AS "voyageRef", rate_pct AS "ratePct" FROM qnm.emea_cargo_quote WHERE effective_date = $1 ORDER BY cargo_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

}

/** Emea cargo quote flags once the treaty year rolls over. */
export function isEmeaCargoQuoteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo quote extracts after the broker amends the slip. */
export function isEmeaCargoQuoteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo quote reports on once the treaty year rolls over. */
export function isEmeaCargoQuoteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo quote recalculates so finance can reconcile. */
export function isEmeaCargoQuoteWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo quote posts after the broker amends the slip. */
export function isEmeaCargoQuoteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo quote screens before it reaches the ledger. */
export function isEmeaCargoQuoteWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo quote extracts before it reaches the ledger. */
export function isEmeaCargoQuoteWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo quote loads for the quarter-end accrual. */
export function isEmeaCargoQuoteWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo quote re-rates for the nightly close. */
export function isEmeaCargoQuoteWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo quote extracts when the surveyor report arrives. */
export function isEmeaCargoQuoteWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo quote re-rates for sanction screening. */
export function isEmeaCargoQuoteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

