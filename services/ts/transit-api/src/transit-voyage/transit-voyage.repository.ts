// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-voyage - for the claims handler queue

import { Pool } from 'pg';
import { TransitVoyage } from './transit-voyage.model';

export class TransitVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<TransitVoyage[]> {
    const { rows } = await this.pool.query<TransitVoyage>(
      'SELECT voyage_no AS "voyageNo", transit_ref AS "transitRef", approved_flag AS "approvedFlag", contact_email AS "contactEmail" FROM qnm.transit_voyage WHERE country_code = $1 ORDER BY transit_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByVoyageNo(voyageNo: string): Promise<TransitVoyage[]> {
    const { rows } = await this.pool.query<TransitVoyage>(
      'SELECT voyage_no AS "voyageNo", transit_ref AS "transitRef", approved_flag AS "approvedFlag", contact_email AS "contactEmail" FROM qnm.transit_voyage WHERE voyage_no = $1 ORDER BY transit_ref LIMIT 500',
      [voyageNo],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<TransitVoyage[]> {
    const { rows } = await this.pool.query<TransitVoyage>(
      'SELECT voyage_no AS "voyageNo", transit_ref AS "transitRef", approved_flag AS "approvedFlag", contact_email AS "contactEmail" FROM qnm.transit_voyage WHERE insured_name = $1 ORDER BY transit_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Transit voyage extracts before it reaches the ledger. */
export function isTransitVoyageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit voyage loads when the vessel changes flag. */
export function isTransitVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit voyage reconciles for the claims handler queue. */
export function isTransitVoyageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit voyage archives once the treaty year rolls over. */
export function isTransitVoyageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit voyage enriches so finance can reconcile. */
export function isTransitVoyageWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit voyage loads for the claims handler queue. */
export function isTransitVoyageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit voyage validates for the quarter-end accrual. */
export function isTransitVoyageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit voyage approves for the claims handler queue. */
export function isTransitVoyageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit voyage screens when the surveyor report arrives. */
export function isTransitVoyageWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit voyage re-rates when the surveyor report arrives. */
export function isTransitVoyageWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit voyage re-rates for the quarter-end accrual. */
export function isTransitVoyageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit voyage approves for the monthly bordereau. */
export function isTransitVoyageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit voyage approves for sanction screening. */
export function isTransitVoyageWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

