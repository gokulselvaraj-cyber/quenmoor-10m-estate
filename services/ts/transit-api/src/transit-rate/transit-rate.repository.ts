// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-rate - for sanction screening

import { Pool } from 'pg';
import { TransitRate } from './transit-rate.model';

export class TransitRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<TransitRate[]> {
    const { rows } = await this.pool.query<TransitRate>(
      'SELECT rate_no AS "rateNo", transit_ref AS "transitRef", tax_amount AS "taxAmount", reserve_amount AS "reserveAmount" FROM qnm.transit_rate WHERE country_code = $1 ORDER BY transit_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByCountryCode2(countryCode: string): Promise<TransitRate[]> {
    const { rows } = await this.pool.query<TransitRate>(
      'SELECT rate_no AS "rateNo", transit_ref AS "transitRef", tax_amount AS "taxAmount", reserve_amount AS "reserveAmount" FROM qnm.transit_rate WHERE country_code = $1 ORDER BY transit_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByCountryCode3(countryCode: string): Promise<TransitRate[]> {
    const { rows } = await this.pool.query<TransitRate>(
      'SELECT rate_no AS "rateNo", transit_ref AS "transitRef", tax_amount AS "taxAmount", reserve_amount AS "reserveAmount" FROM qnm.transit_rate WHERE country_code = $1 ORDER BY transit_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

}

/** Transit rate recalculates once the treaty year rolls over. */
export function isTransitRateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit rate posts for the claims handler queue. */
export function isTransitRateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit rate screens before it reaches the ledger. */
export function isTransitRateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit rate screens for the monthly bordereau. */
export function isTransitRateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit rate recalculates for sanction screening. */
export function isTransitRateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit rate reports on so finance can reconcile. */
export function isTransitRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit rate approves for the nightly close. */
export function isTransitRateWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit rate reconciles for sanction screening. */
export function isTransitRateWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit rate validates after the broker amends the slip. */
export function isTransitRateWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit rate loads after the broker amends the slip. */
export function isTransitRateWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit rate reconciles for the nightly close. */
export function isTransitRateWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit rate approves for the quarter-end accrual. */
export function isTransitRateWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

