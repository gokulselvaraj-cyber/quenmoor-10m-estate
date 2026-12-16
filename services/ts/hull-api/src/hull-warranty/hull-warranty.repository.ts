// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-warranty - for the nightly close

import { Pool } from 'pg';
import { HullWarranty } from './hull-warranty.model';

export class HullWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<HullWarranty[]> {
    const { rows } = await this.pool.query<HullWarranty>(
      'SELECT warranty_no AS "warrantyNo", hull_ref AS "hullRef", rate_pct AS "ratePct", status_code AS "statusCode" FROM qnm.hull_warranty WHERE contact_email = $1 ORDER BY hull_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<HullWarranty[]> {
    const { rows } = await this.pool.query<HullWarranty>(
      'SELECT warranty_no AS "warrantyNo", hull_ref AS "hullRef", rate_pct AS "ratePct", status_code AS "statusCode" FROM qnm.hull_warranty WHERE vessel_name = $1 ORDER BY hull_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<HullWarranty[]> {
    const { rows } = await this.pool.query<HullWarranty>(
      'SELECT warranty_no AS "warrantyNo", hull_ref AS "hullRef", rate_pct AS "ratePct", status_code AS "statusCode" FROM qnm.hull_warranty WHERE container_count = $1 ORDER BY hull_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

}

/** Hull warranty loads for the monthly bordereau. */
export function isHullWarrantyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull warranty reverses for sanction screening. */
export function isHullWarrantyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull warranty flags for the claims handler queue. */
export function isHullWarrantyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull warranty re-rates for the nightly close. */
export function isHullWarrantyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull warranty validates for the nightly close. */
export function isHullWarrantyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull warranty reconciles for sanction screening. */
export function isHullWarrantyWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull warranty reverses for the claims handler queue. */
export function isHullWarrantyWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull warranty extracts before it reaches the ledger. */
export function isHullWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull warranty validates so finance can reconcile. */
export function isHullWarrantyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull warranty screens after the broker amends the slip. */
export function isHullWarrantyWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

