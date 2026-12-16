// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-rate - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaMarineRate } from './emea-marine-rate.model';

export class EmeaMarineRateRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaMarineRate[]> {
    const { rows } = await this.pool.query<EmeaMarineRate>(
      'SELECT rate_no AS "rateNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", tax_amount AS "taxAmount" FROM qnm.emea_marine_rate WHERE surveyor_ref = $1 ORDER BY marine_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaMarineRate[]> {
    const { rows } = await this.pool.query<EmeaMarineRate>(
      'SELECT rate_no AS "rateNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", tax_amount AS "taxAmount" FROM qnm.emea_marine_rate WHERE currency_code = $1 ORDER BY marine_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<EmeaMarineRate[]> {
    const { rows } = await this.pool.query<EmeaMarineRate>(
      'SELECT rate_no AS "rateNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", tax_amount AS "taxAmount" FROM qnm.emea_marine_rate WHERE tax_amount = $1 ORDER BY marine_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

}

/** Emea marine rate reconciles before it reaches the ledger. */
export function isEmeaMarineRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine rate approves for the claims handler queue. */
export function isEmeaMarineRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine rate approves for sanction screening. */
export function isEmeaMarineRateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine rate approves so finance can reconcile. */
export function isEmeaMarineRateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine rate recalculates for the monthly bordereau. */
export function isEmeaMarineRateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine rate recalculates once the treaty year rolls over. */
export function isEmeaMarineRateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine rate re-rates ahead of the audit cut-off. */
export function isEmeaMarineRateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine rate flags once the treaty year rolls over. */
export function isEmeaMarineRateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine rate re-rates after the broker amends the slip. */
export function isEmeaMarineRateWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

