// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-premium - for sanction screening

import { Pool } from 'pg';
import { EmeaInlandPremium } from './emea-inland-premium.model';

export class EmeaInlandPremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaInlandPremium[]> {
    const { rows } = await this.pool.query<EmeaInlandPremium>(
      'SELECT premium_no AS "premiumNo", inland_ref AS "inlandRef", cancelled_flag AS "cancelledFlag", currency_code AS "currencyCode" FROM qnm.emea_inland_premium WHERE effective_date = $1 ORDER BY inland_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaInlandPremium[]> {
    const { rows } = await this.pool.query<EmeaInlandPremium>(
      'SELECT premium_no AS "premiumNo", inland_ref AS "inlandRef", cancelled_flag AS "cancelledFlag", currency_code AS "currencyCode" FROM qnm.emea_inland_premium WHERE country_code = $1 ORDER BY inland_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaInlandPremium[]> {
    const { rows } = await this.pool.query<EmeaInlandPremium>(
      'SELECT premium_no AS "premiumNo", inland_ref AS "inlandRef", cancelled_flag AS "cancelledFlag", currency_code AS "currencyCode" FROM qnm.emea_inland_premium WHERE currency_code = $1 ORDER BY inland_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

}

/** Emea inland premium re-rates for the monthly bordereau. */
export function isEmeaInlandPremiumWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland premium reverses for sanction screening. */
export function isEmeaInlandPremiumWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland premium recalculates for the claims handler queue. */
export function isEmeaInlandPremiumWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland premium loads when the vessel changes flag. */
export function isEmeaInlandPremiumWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland premium screens when the vessel changes flag. */
export function isEmeaInlandPremiumWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland premium validates so finance can reconcile. */
export function isEmeaInlandPremiumWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland premium recalculates for the nightly close. */
export function isEmeaInlandPremiumWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland premium reports on once the treaty year rolls over. */
export function isEmeaInlandPremiumWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

