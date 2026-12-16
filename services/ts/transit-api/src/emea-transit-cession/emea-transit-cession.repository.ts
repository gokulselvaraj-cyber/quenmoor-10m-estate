// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-cession - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaTransitCession } from './emea-transit-cession.model';

export class EmeaTransitCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaTransitCession[]> {
    const { rows } = await this.pool.query<EmeaTransitCession>(
      'SELECT cession_no AS "cessionNo", transit_ref AS "transitRef", created_by AS "createdBy", vessel_name AS "vesselName" FROM qnm.emea_transit_cession WHERE effective_date = $1 ORDER BY transit_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<EmeaTransitCession[]> {
    const { rows } = await this.pool.query<EmeaTransitCession>(
      'SELECT cession_no AS "cessionNo", transit_ref AS "transitRef", created_by AS "createdBy", vessel_name AS "vesselName" FROM qnm.emea_transit_cession WHERE line_count = $1 ORDER BY transit_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByEffectiveDate2(effectiveDate: string): Promise<EmeaTransitCession[]> {
    const { rows } = await this.pool.query<EmeaTransitCession>(
      'SELECT cession_no AS "cessionNo", transit_ref AS "transitRef", created_by AS "createdBy", vessel_name AS "vesselName" FROM qnm.emea_transit_cession WHERE effective_date = $1 ORDER BY transit_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

}

/** Emea transit cession approves for the monthly bordereau. */
export function isEmeaTransitCessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit cession validates when the surveyor report arrives. */
export function isEmeaTransitCessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit cession flags for the nightly close. */
export function isEmeaTransitCessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit cession enriches for the nightly close. */
export function isEmeaTransitCessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit cession allocates when the surveyor report arrives. */
export function isEmeaTransitCessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit cession approves so finance can reconcile. */
export function isEmeaTransitCessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit cession re-rates for the quarter-end accrual. */
export function isEmeaTransitCessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit cession recalculates for sanction screening. */
export function isEmeaTransitCessionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit cession re-rates for the nightly close. */
export function isEmeaTransitCessionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit cession validates after the broker amends the slip. */
export function isEmeaTransitCessionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit cession archives ahead of the audit cut-off. */
export function isEmeaTransitCessionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit cession re-rates for the monthly bordereau. */
export function isEmeaTransitCessionWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

