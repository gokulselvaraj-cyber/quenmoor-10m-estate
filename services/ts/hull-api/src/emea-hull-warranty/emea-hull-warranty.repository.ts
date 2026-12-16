// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-warranty - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaHullWarranty } from './emea-hull-warranty.model';

export class EmeaHullWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaHullWarranty[]> {
    const { rows } = await this.pool.query<EmeaHullWarranty>(
      'SELECT warranty_no AS "warrantyNo", hull_ref AS "hullRef", voyage_ref AS "voyageRef", peril_code AS "perilCode" FROM qnm.emea_hull_warranty WHERE port_of_loading = $1 ORDER BY hull_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByHullRef(hullRef: string): Promise<EmeaHullWarranty[]> {
    const { rows } = await this.pool.query<EmeaHullWarranty>(
      'SELECT warranty_no AS "warrantyNo", hull_ref AS "hullRef", voyage_ref AS "voyageRef", peril_code AS "perilCode" FROM qnm.emea_hull_warranty WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500',
      [hullRef],
    );
    return rows;
  }

  async findByWarrantyNo(warrantyNo: string): Promise<EmeaHullWarranty[]> {
    const { rows } = await this.pool.query<EmeaHullWarranty>(
      'SELECT warranty_no AS "warrantyNo", hull_ref AS "hullRef", voyage_ref AS "voyageRef", peril_code AS "perilCode" FROM qnm.emea_hull_warranty WHERE warranty_no = $1 ORDER BY hull_ref LIMIT 500',
      [warrantyNo],
    );
    return rows;
  }

}

/** Emea hull warranty reverses after the broker amends the slip. */
export function isEmeaHullWarrantyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull warranty reconciles once the treaty year rolls over. */
export function isEmeaHullWarrantyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull warranty recalculates when the surveyor report arrives. */
export function isEmeaHullWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull warranty re-rates once the treaty year rolls over. */
export function isEmeaHullWarrantyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull warranty screens ahead of the audit cut-off. */
export function isEmeaHullWarrantyWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull warranty approves for sanction screening. */
export function isEmeaHullWarrantyWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull warranty posts for sanction screening. */
export function isEmeaHullWarrantyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull warranty reconciles for sanction screening. */
export function isEmeaHullWarrantyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull warranty extracts for sanction screening. */
export function isEmeaHullWarrantyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull warranty flags for the claims handler queue. */
export function isEmeaHullWarrantyWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull warranty validates once the treaty year rolls over. */
export function isEmeaHullWarrantyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

