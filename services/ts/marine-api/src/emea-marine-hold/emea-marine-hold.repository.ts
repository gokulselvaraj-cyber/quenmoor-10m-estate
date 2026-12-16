// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-hold - for sanction screening

import { Pool } from 'pg';
import { EmeaMarineHold } from './emea-marine-hold.model';

export class EmeaMarineHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<EmeaMarineHold[]> {
    const { rows } = await this.pool.query<EmeaMarineHold>(
      'SELECT hold_no AS "holdNo", marine_ref AS "marineRef", currency_code AS "currencyCode", peril_code AS "perilCode" FROM qnm.emea_marine_hold WHERE country_code = $1 ORDER BY marine_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaMarineHold[]> {
    const { rows } = await this.pool.query<EmeaMarineHold>(
      'SELECT hold_no AS "holdNo", marine_ref AS "marineRef", currency_code AS "currencyCode", peril_code AS "perilCode" FROM qnm.emea_marine_hold WHERE contact_email = $1 ORDER BY marine_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaMarineHold[]> {
    const { rows } = await this.pool.query<EmeaMarineHold>(
      'SELECT hold_no AS "holdNo", marine_ref AS "marineRef", currency_code AS "currencyCode", peril_code AS "perilCode" FROM qnm.emea_marine_hold WHERE priority = $1 ORDER BY marine_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

}

/** Emea marine hold posts after the broker amends the slip. */
export function isEmeaMarineHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine hold screens when the vessel changes flag. */
export function isEmeaMarineHoldWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine hold archives for sanction screening. */
export function isEmeaMarineHoldWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine hold enriches for sanction screening. */
export function isEmeaMarineHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine hold extracts so finance can reconcile. */
export function isEmeaMarineHoldWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine hold reverses for the monthly bordereau. */
export function isEmeaMarineHoldWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine hold extracts when the surveyor report arrives. */
export function isEmeaMarineHoldWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

