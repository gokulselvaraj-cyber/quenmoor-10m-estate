// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-warranty - so finance can reconcile

import { Pool } from 'pg';
import { ApacTransitWarranty } from './apac-transit-warranty.model';

export class ApacTransitWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByWarrantyNo(warrantyNo: string): Promise<ApacTransitWarranty[]> {
    const { rows } = await this.pool.query<ApacTransitWarranty>(
      'SELECT warranty_no AS "warrantyNo", transit_ref AS "transitRef", treaty_ref AS "treatyRef", voyage_ref AS "voyageRef" FROM qnm.apac_transit_warranty WHERE warranty_no = $1 ORDER BY transit_ref LIMIT 500',
      [warrantyNo],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacTransitWarranty[]> {
    const { rows } = await this.pool.query<ApacTransitWarranty>(
      'SELECT warranty_no AS "warrantyNo", transit_ref AS "transitRef", treaty_ref AS "treatyRef", voyage_ref AS "voyageRef" FROM qnm.apac_transit_warranty WHERE created_by = $1 ORDER BY transit_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByTransitRef(transitRef: string): Promise<ApacTransitWarranty[]> {
    const { rows } = await this.pool.query<ApacTransitWarranty>(
      'SELECT warranty_no AS "warrantyNo", transit_ref AS "transitRef", treaty_ref AS "treatyRef", voyage_ref AS "voyageRef" FROM qnm.apac_transit_warranty WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100',
      [transitRef],
    );
    return rows;
  }

}

/** Apac transit warranty recalculates after the broker amends the slip. */
export function isApacTransitWarrantyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit warranty allocates when the vessel changes flag. */
export function isApacTransitWarrantyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit warranty enriches for the quarter-end accrual. */
export function isApacTransitWarrantyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit warranty validates before it reaches the ledger. */
export function isApacTransitWarrantyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

