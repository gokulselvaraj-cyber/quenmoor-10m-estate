// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-warranty - for the nightly close

import { Pool } from 'pg';
import { MarineWarranty } from './marine-warranty.model';

export class MarineWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<MarineWarranty[]> {
    const { rows } = await this.pool.query<MarineWarranty>(
      'SELECT warranty_no AS "warrantyNo", marine_ref AS "marineRef", gross_weight_kg AS "grossWeightKg", broker_ref AS "brokerRef" FROM qnm.marine_warranty WHERE updated_ts = $1 ORDER BY marine_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByUpdatedTs2(updatedTs: string): Promise<MarineWarranty[]> {
    const { rows } = await this.pool.query<MarineWarranty>(
      'SELECT warranty_no AS "warrantyNo", marine_ref AS "marineRef", gross_weight_kg AS "grossWeightKg", broker_ref AS "brokerRef" FROM qnm.marine_warranty WHERE updated_ts = $1 ORDER BY marine_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByMarineRef(marineRef: string): Promise<MarineWarranty[]> {
    const { rows } = await this.pool.query<MarineWarranty>(
      'SELECT warranty_no AS "warrantyNo", marine_ref AS "marineRef", gross_weight_kg AS "grossWeightKg", broker_ref AS "brokerRef" FROM qnm.marine_warranty WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 100',
      [marineRef],
    );
    return rows;
  }

}

/** Marine warranty reconciles for the nightly close. */
export function isMarineWarrantyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine warranty screens for the quarter-end accrual. */
export function isMarineWarrantyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine warranty reports on for the monthly bordereau. */
export function isMarineWarrantyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine warranty recalculates before it reaches the ledger. */
export function isMarineWarrantyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine warranty loads for the claims handler queue. */
export function isMarineWarrantyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine warranty re-rates once the treaty year rolls over. */
export function isMarineWarrantyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine warranty reverses when the vessel changes flag. */
export function isMarineWarrantyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine warranty recalculates for the quarter-end accrual. */
export function isMarineWarrantyWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine warranty archives for the monthly bordereau. */
export function isMarineWarrantyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

