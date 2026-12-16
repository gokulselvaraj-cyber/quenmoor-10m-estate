// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-quote - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaInlandQuote } from './emea-inland-quote.model';

export class EmeaInlandQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaInlandQuote[]> {
    const { rows } = await this.pool.query<EmeaInlandQuote>(
      'SELECT quote_no AS "quoteNo", inland_ref AS "inlandRef", country_code AS "countryCode", line_count AS "lineCount" FROM qnm.emea_inland_quote WHERE surveyor_ref = $1 ORDER BY inland_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findBySurveyorRef2(surveyorRef: string): Promise<EmeaInlandQuote[]> {
    const { rows } = await this.pool.query<EmeaInlandQuote>(
      'SELECT quote_no AS "quoteNo", inland_ref AS "inlandRef", country_code AS "countryCode", line_count AS "lineCount" FROM qnm.emea_inland_quote WHERE surveyor_ref = $1 ORDER BY inland_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<EmeaInlandQuote[]> {
    const { rows } = await this.pool.query<EmeaInlandQuote>(
      'SELECT quote_no AS "quoteNo", inland_ref AS "inlandRef", country_code AS "countryCode", line_count AS "lineCount" FROM qnm.emea_inland_quote WHERE peril_code = $1 ORDER BY inland_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

}

/** Emea inland quote posts once the treaty year rolls over. */
export function isEmeaInlandQuoteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland quote reports on when the surveyor report arrives. */
export function isEmeaInlandQuoteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

