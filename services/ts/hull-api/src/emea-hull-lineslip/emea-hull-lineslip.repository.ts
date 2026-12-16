// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-lineslip - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaHullLineslip } from './emea-hull-lineslip.model';

export class EmeaHullLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByHullRef(hullRef: string): Promise<EmeaHullLineslip[]> {
    const { rows } = await this.pool.query<EmeaHullLineslip>(
      'SELECT lineslip_no AS "lineslipNo", hull_ref AS "hullRef", gross_weight_kg AS "grossWeightKg", expiry_date AS "expiryDate" FROM qnm.emea_hull_lineslip WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500',
      [hullRef],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaHullLineslip[]> {
    const { rows } = await this.pool.query<EmeaHullLineslip>(
      'SELECT lineslip_no AS "lineslipNo", hull_ref AS "hullRef", gross_weight_kg AS "grossWeightKg", expiry_date AS "expiryDate" FROM qnm.emea_hull_lineslip WHERE insured_name = $1 ORDER BY hull_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaHullLineslip[]> {
    const { rows } = await this.pool.query<EmeaHullLineslip>(
      'SELECT lineslip_no AS "lineslipNo", hull_ref AS "hullRef", gross_weight_kg AS "grossWeightKg", expiry_date AS "expiryDate" FROM qnm.emea_hull_lineslip WHERE voyage_ref = $1 ORDER BY hull_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Emea hull lineslip posts when the surveyor report arrives. */
export function isEmeaHullLineslipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip allocates for the nightly close. */
export function isEmeaHullLineslipWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip enriches when the surveyor report arrives. */
export function isEmeaHullLineslipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip enriches once the treaty year rolls over. */
export function isEmeaHullLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip allocates so finance can reconcile. */
export function isEmeaHullLineslipWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip reconciles for the quarter-end accrual. */
export function isEmeaHullLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip validates for the nightly close. */
export function isEmeaHullLineslipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip approves for the monthly bordereau. */
export function isEmeaHullLineslipWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip archives for the quarter-end accrual. */
export function isEmeaHullLineslipWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

