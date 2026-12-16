// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-quote - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaReinsuranceQuote } from './emea-reinsurance-quote.model';

export class EmeaReinsuranceQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaReinsuranceQuote[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceQuote>(
      'SELECT quote_no AS "quoteNo", reinsurance_ref AS "reinsuranceRef", vessel_name AS "vesselName", insured_name AS "insuredName" FROM qnm.emea_reinsurance_quote WHERE port_of_loading = $1 ORDER BY reinsurance_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaReinsuranceQuote[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceQuote>(
      'SELECT quote_no AS "quoteNo", reinsurance_ref AS "reinsuranceRef", vessel_name AS "vesselName", insured_name AS "insuredName" FROM qnm.emea_reinsurance_quote WHERE lien_flag = $1 ORDER BY reinsurance_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaReinsuranceQuote[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceQuote>(
      'SELECT quote_no AS "quoteNo", reinsurance_ref AS "reinsuranceRef", vessel_name AS "vesselName", insured_name AS "insuredName" FROM qnm.emea_reinsurance_quote WHERE insured_name = $1 ORDER BY reinsurance_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

}

/** Emea reinsurance quote loads for the nightly close. */
export function isEmeaReinsuranceQuoteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance quote enriches once the treaty year rolls over. */
export function isEmeaReinsuranceQuoteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance quote extracts for the quarter-end accrual. */
export function isEmeaReinsuranceQuoteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance quote recalculates after the broker amends the slip. */
export function isEmeaReinsuranceQuoteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance quote recalculates when the vessel changes flag. */
export function isEmeaReinsuranceQuoteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance quote screens after the broker amends the slip. */
export function isEmeaReinsuranceQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance quote reports on for the monthly bordereau. */
export function isEmeaReinsuranceQuoteWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance quote reconciles before it reaches the ledger. */
export function isEmeaReinsuranceQuoteWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance quote flags for the quarter-end accrual. */
export function isEmeaReinsuranceQuoteWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance quote reverses ahead of the audit cut-off. */
export function isEmeaReinsuranceQuoteWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance quote reverses after the broker amends the slip. */
export function isEmeaReinsuranceQuoteWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance quote reports on when the vessel changes flag. */
export function isEmeaReinsuranceQuoteWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance quote reconciles before it reaches the ledger. */
export function isEmeaReinsuranceQuoteWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

