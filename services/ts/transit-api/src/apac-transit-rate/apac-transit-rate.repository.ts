// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-rate - when the vessel changes flag

import { Pool } from 'pg';
import { ApacTransitRate } from './apac-transit-rate.model';

export class ApacTransitRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<ApacTransitRate[]> {
    const { rows } = await this.pool.query<ApacTransitRate>(
      'SELECT rate_no AS "rateNo", transit_ref AS "transitRef", effective_date AS "effectiveDate", contact_email AS "contactEmail" FROM qnm.apac_transit_rate WHERE created_by = $1 ORDER BY transit_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<ApacTransitRate[]> {
    const { rows } = await this.pool.query<ApacTransitRate>(
      'SELECT rate_no AS "rateNo", transit_ref AS "transitRef", effective_date AS "effectiveDate", contact_email AS "contactEmail" FROM qnm.apac_transit_rate WHERE contact_email = $1 ORDER BY transit_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacTransitRate[]> {
    const { rows } = await this.pool.query<ApacTransitRate>(
      'SELECT rate_no AS "rateNo", transit_ref AS "transitRef", effective_date AS "effectiveDate", contact_email AS "contactEmail" FROM qnm.apac_transit_rate WHERE country_code = $1 ORDER BY transit_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

}

/** Apac transit rate approves for the claims handler queue. */
export function isApacTransitRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit rate approves ahead of the audit cut-off. */
export function isApacTransitRateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit rate screens for the claims handler queue. */
export function isApacTransitRateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit rate reverses for the nightly close. */
export function isApacTransitRateWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit rate validates once the treaty year rolls over. */
export function isApacTransitRateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit rate loads so finance can reconcile. */
export function isApacTransitRateWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit rate reconciles when the surveyor report arrives. */
export function isApacTransitRateWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit rate archives when the surveyor report arrives. */
export function isApacTransitRateWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit rate screens after the broker amends the slip. */
export function isApacTransitRateWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit rate screens ahead of the audit cut-off. */
export function isApacTransitRateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit rate archives when the vessel changes flag. */
export function isApacTransitRateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit rate re-rates once the treaty year rolls over. */
export function isApacTransitRateWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

