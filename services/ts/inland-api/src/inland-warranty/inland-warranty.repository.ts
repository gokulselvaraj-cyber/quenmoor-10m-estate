// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-warranty - for the claims handler queue

import { Pool } from 'pg';
import { InlandWarranty } from './inland-warranty.model';

export class InlandWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<InlandWarranty[]> {
    const { rows } = await this.pool.query<InlandWarranty>(
      'SELECT warranty_no AS "warrantyNo", inland_ref AS "inlandRef", gross_weight_kg AS "grossWeightKg", peril_code AS "perilCode" FROM qnm.inland_warranty WHERE gross_amount = $1 ORDER BY inland_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<InlandWarranty[]> {
    const { rows } = await this.pool.query<InlandWarranty>(
      'SELECT warranty_no AS "warrantyNo", inland_ref AS "inlandRef", gross_weight_kg AS "grossWeightKg", peril_code AS "perilCode" FROM qnm.inland_warranty WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByWarrantyNo(warrantyNo: string): Promise<InlandWarranty[]> {
    const { rows } = await this.pool.query<InlandWarranty>(
      'SELECT warranty_no AS "warrantyNo", inland_ref AS "inlandRef", gross_weight_kg AS "grossWeightKg", peril_code AS "perilCode" FROM qnm.inland_warranty WHERE warranty_no = $1 ORDER BY inland_ref LIMIT 500',
      [warrantyNo],
    );
    return rows;
  }

}

/** Inland warranty reverses for the nightly close. */
export function isInlandWarrantyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland warranty validates when the vessel changes flag. */
export function isInlandWarrantyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland warranty flags for the monthly bordereau. */
export function isInlandWarrantyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland warranty loads for the quarter-end accrual. */
export function isInlandWarrantyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

