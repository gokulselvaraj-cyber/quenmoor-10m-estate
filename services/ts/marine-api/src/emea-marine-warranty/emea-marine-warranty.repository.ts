// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-warranty - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaMarineWarranty } from './emea-marine-warranty.model';

export class EmeaMarineWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByWarrantyNo(warrantyNo: string): Promise<EmeaMarineWarranty[]> {
    const { rows } = await this.pool.query<EmeaMarineWarranty>(
      'SELECT warranty_no AS "warrantyNo", marine_ref AS "marineRef", created_ts AS "createdTs", tax_amount AS "taxAmount" FROM qnm.emea_marine_warranty WHERE warranty_no = $1 ORDER BY marine_ref LIMIT 500',
      [warrantyNo],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaMarineWarranty[]> {
    const { rows } = await this.pool.query<EmeaMarineWarranty>(
      'SELECT warranty_no AS "warrantyNo", marine_ref AS "marineRef", created_ts AS "createdTs", tax_amount AS "taxAmount" FROM qnm.emea_marine_warranty WHERE expiry_date = $1 ORDER BY marine_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaMarineWarranty[]> {
    const { rows } = await this.pool.query<EmeaMarineWarranty>(
      'SELECT warranty_no AS "warrantyNo", marine_ref AS "marineRef", created_ts AS "createdTs", tax_amount AS "taxAmount" FROM qnm.emea_marine_warranty WHERE status_code = $1 ORDER BY marine_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Emea marine warranty reconciles before it reaches the ledger. */
export function isEmeaMarineWarrantyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine warranty enriches for sanction screening. */
export function isEmeaMarineWarrantyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine warranty reverses for sanction screening. */
export function isEmeaMarineWarrantyWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine warranty posts for the quarter-end accrual. */
export function isEmeaMarineWarrantyWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine warranty flags for the monthly bordereau. */
export function isEmeaMarineWarrantyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine warranty archives when the surveyor report arrives. */
export function isEmeaMarineWarrantyWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine warranty reports on when the surveyor report arrives. */
export function isEmeaMarineWarrantyWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine warranty enriches after the broker amends the slip. */
export function isEmeaMarineWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

