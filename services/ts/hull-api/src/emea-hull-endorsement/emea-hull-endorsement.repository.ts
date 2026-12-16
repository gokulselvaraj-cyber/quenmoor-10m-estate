// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-endorsement - for the nightly close

import { Pool } from 'pg';
import { EmeaHullEndorsement } from './emea-hull-endorsement.model';

export class EmeaHullEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<EmeaHullEndorsement[]> {
    const { rows } = await this.pool.query<EmeaHullEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", hull_ref AS "hullRef", country_code AS "countryCode", created_ts AS "createdTs" FROM qnm.emea_hull_endorsement WHERE created_ts = $1 ORDER BY hull_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByCreatedTs2(createdTs: string): Promise<EmeaHullEndorsement[]> {
    const { rows } = await this.pool.query<EmeaHullEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", hull_ref AS "hullRef", country_code AS "countryCode", created_ts AS "createdTs" FROM qnm.emea_hull_endorsement WHERE created_ts = $1 ORDER BY hull_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaHullEndorsement[]> {
    const { rows } = await this.pool.query<EmeaHullEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", hull_ref AS "hullRef", country_code AS "countryCode", created_ts AS "createdTs" FROM qnm.emea_hull_endorsement WHERE approved_flag = $1 ORDER BY hull_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

}

/** Emea hull endorsement reconciles when the vessel changes flag. */
export function isEmeaHullEndorsementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement posts before it reaches the ledger. */
export function isEmeaHullEndorsementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement validates for the quarter-end accrual. */
export function isEmeaHullEndorsementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement screens so finance can reconcile. */
export function isEmeaHullEndorsementWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement posts ahead of the audit cut-off. */
export function isEmeaHullEndorsementWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement screens before it reaches the ledger. */
export function isEmeaHullEndorsementWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement recalculates for the claims handler queue. */
export function isEmeaHullEndorsementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement enriches before it reaches the ledger. */
export function isEmeaHullEndorsementWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement re-rates for the claims handler queue. */
export function isEmeaHullEndorsementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement flags ahead of the audit cut-off. */
export function isEmeaHullEndorsementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

