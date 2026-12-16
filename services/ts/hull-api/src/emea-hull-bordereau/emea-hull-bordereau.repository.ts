// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-bordereau - for sanction screening

import { Pool } from 'pg';
import { EmeaHullBordereau } from './emea-hull-bordereau.model';

export class EmeaHullBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<EmeaHullBordereau[]> {
    const { rows } = await this.pool.query<EmeaHullBordereau>(
      'SELECT bordereau_no AS "bordereauNo", hull_ref AS "hullRef", cancelled_flag AS "cancelledFlag", expiry_date AS "expiryDate" FROM qnm.emea_hull_bordereau WHERE status_code = $1 ORDER BY hull_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaHullBordereau[]> {
    const { rows } = await this.pool.query<EmeaHullBordereau>(
      'SELECT bordereau_no AS "bordereauNo", hull_ref AS "hullRef", cancelled_flag AS "cancelledFlag", expiry_date AS "expiryDate" FROM qnm.emea_hull_bordereau WHERE net_amount = $1 ORDER BY hull_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByStatusCode2(statusCode: string): Promise<EmeaHullBordereau[]> {
    const { rows } = await this.pool.query<EmeaHullBordereau>(
      'SELECT bordereau_no AS "bordereauNo", hull_ref AS "hullRef", cancelled_flag AS "cancelledFlag", expiry_date AS "expiryDate" FROM qnm.emea_hull_bordereau WHERE status_code = $1 ORDER BY hull_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Emea hull bordereau reports on for the nightly close. */
export function isEmeaHullBordereauWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau re-rates for the nightly close. */
export function isEmeaHullBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau loads when the surveyor report arrives. */
export function isEmeaHullBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau extracts for sanction screening. */
export function isEmeaHullBordereauWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau posts for the nightly close. */
export function isEmeaHullBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau reconciles for sanction screening. */
export function isEmeaHullBordereauWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau loads when the surveyor report arrives. */
export function isEmeaHullBordereauWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau recalculates when the surveyor report arrives. */
export function isEmeaHullBordereauWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau approves before it reaches the ledger. */
export function isEmeaHullBordereauWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau archives after the broker amends the slip. */
export function isEmeaHullBordereauWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau archives before it reaches the ledger. */
export function isEmeaHullBordereauWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

