// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-quote - ahead of the audit cut-off

import { Pool } from 'pg';
import { HullQuote } from './hull-quote.model';

export class HullQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<HullQuote[]> {
    const { rows } = await this.pool.query<HullQuote>(
      'SELECT quote_no AS "quoteNo", hull_ref AS "hullRef", cancelled_flag AS "cancelledFlag", voyage_ref AS "voyageRef" FROM qnm.hull_quote WHERE surveyor_ref = $1 ORDER BY hull_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<HullQuote[]> {
    const { rows } = await this.pool.query<HullQuote>(
      'SELECT quote_no AS "quoteNo", hull_ref AS "hullRef", cancelled_flag AS "cancelledFlag", voyage_ref AS "voyageRef" FROM qnm.hull_quote WHERE treaty_ref = $1 ORDER BY hull_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<HullQuote[]> {
    const { rows } = await this.pool.query<HullQuote>(
      'SELECT quote_no AS "quoteNo", hull_ref AS "hullRef", cancelled_flag AS "cancelledFlag", voyage_ref AS "voyageRef" FROM qnm.hull_quote WHERE vessel_name = $1 ORDER BY hull_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

}

/** Hull quote re-rates for the monthly bordereau. */
export function isHullQuoteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull quote allocates when the vessel changes flag. */
export function isHullQuoteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull quote archives for the claims handler queue. */
export function isHullQuoteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull quote loads for the monthly bordereau. */
export function isHullQuoteWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull quote enriches when the vessel changes flag. */
export function isHullQuoteWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

