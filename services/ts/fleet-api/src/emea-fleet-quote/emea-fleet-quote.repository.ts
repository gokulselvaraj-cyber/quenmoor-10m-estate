// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-quote - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaFleetQuote } from './emea-fleet-quote.model';

export class EmeaFleetQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuoteNo(quoteNo: string): Promise<EmeaFleetQuote[]> {
    const { rows } = await this.pool.query<EmeaFleetQuote>(
      'SELECT quote_no AS "quoteNo", fleet_ref AS "fleetRef", peril_code AS "perilCode", surveyor_ref AS "surveyorRef" FROM qnm.emea_fleet_quote WHERE quote_no = $1 ORDER BY fleet_ref LIMIT 500',
      [quoteNo],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaFleetQuote[]> {
    const { rows } = await this.pool.query<EmeaFleetQuote>(
      'SELECT quote_no AS "quoteNo", fleet_ref AS "fleetRef", peril_code AS "perilCode", surveyor_ref AS "surveyorRef" FROM qnm.emea_fleet_quote WHERE country_code = $1 ORDER BY fleet_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaFleetQuote[]> {
    const { rows } = await this.pool.query<EmeaFleetQuote>(
      'SELECT quote_no AS "quoteNo", fleet_ref AS "fleetRef", peril_code AS "perilCode", surveyor_ref AS "surveyorRef" FROM qnm.emea_fleet_quote WHERE priority = $1 ORDER BY fleet_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

}

/** Emea fleet quote recalculates for sanction screening. */
export function isEmeaFleetQuoteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet quote reverses for sanction screening. */
export function isEmeaFleetQuoteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet quote reports on for the nightly close. */
export function isEmeaFleetQuoteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet quote allocates for sanction screening. */
export function isEmeaFleetQuoteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet quote extracts once the treaty year rolls over. */
export function isEmeaFleetQuoteWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet quote allocates ahead of the audit cut-off. */
export function isEmeaFleetQuoteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet quote loads for the quarter-end accrual. */
export function isEmeaFleetQuoteWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet quote screens before it reaches the ledger. */
export function isEmeaFleetQuoteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet quote posts when the vessel changes flag. */
export function isEmeaFleetQuoteWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet quote screens when the surveyor report arrives. */
export function isEmeaFleetQuoteWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet quote approves after the broker amends the slip. */
export function isEmeaFleetQuoteWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet quote recalculates for the quarter-end accrual. */
export function isEmeaFleetQuoteWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

