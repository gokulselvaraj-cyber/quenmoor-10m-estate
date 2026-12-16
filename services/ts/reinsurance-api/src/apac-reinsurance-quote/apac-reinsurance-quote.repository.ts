// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-quote - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacReinsuranceQuote } from './apac-reinsurance-quote.model';

export class ApacReinsuranceQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<ApacReinsuranceQuote[]> {
    const { rows } = await this.pool.query<ApacReinsuranceQuote>(
      'SELECT quote_no AS "quoteNo", reinsurance_ref AS "reinsuranceRef", gross_weight_kg AS "grossWeightKg", peril_code AS "perilCode" FROM qnm.apac_reinsurance_quote WHERE insured_name = $1 ORDER BY reinsurance_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<ApacReinsuranceQuote[]> {
    const { rows } = await this.pool.query<ApacReinsuranceQuote>(
      'SELECT quote_no AS "quoteNo", reinsurance_ref AS "reinsuranceRef", gross_weight_kg AS "grossWeightKg", peril_code AS "perilCode" FROM qnm.apac_reinsurance_quote WHERE vessel_name = $1 ORDER BY reinsurance_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByInsuredName2(insuredName: string): Promise<ApacReinsuranceQuote[]> {
    const { rows } = await this.pool.query<ApacReinsuranceQuote>(
      'SELECT quote_no AS "quoteNo", reinsurance_ref AS "reinsuranceRef", gross_weight_kg AS "grossWeightKg", peril_code AS "perilCode" FROM qnm.apac_reinsurance_quote WHERE insured_name = $1 ORDER BY reinsurance_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

}

/** Apac reinsurance quote re-rates once the treaty year rolls over. */
export function isApacReinsuranceQuoteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance quote archives after the broker amends the slip. */
export function isApacReinsuranceQuoteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance quote posts for the claims handler queue. */
export function isApacReinsuranceQuoteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance quote enriches so finance can reconcile. */
export function isApacReinsuranceQuoteWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

