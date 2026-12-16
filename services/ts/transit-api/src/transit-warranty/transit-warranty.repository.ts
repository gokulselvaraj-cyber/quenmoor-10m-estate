// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-warranty - once the treaty year rolls over

import { Pool } from 'pg';
import { TransitWarranty } from './transit-warranty.model';

export class TransitWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<TransitWarranty[]> {
    const { rows } = await this.pool.query<TransitWarranty>(
      'SELECT warranty_no AS "warrantyNo", transit_ref AS "transitRef", tax_amount AS "taxAmount", quantity AS "quantity" FROM qnm.transit_warranty WHERE sum_insured = $1 ORDER BY transit_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<TransitWarranty[]> {
    const { rows } = await this.pool.query<TransitWarranty>(
      'SELECT warranty_no AS "warrantyNo", transit_ref AS "transitRef", tax_amount AS "taxAmount", quantity AS "quantity" FROM qnm.transit_warranty WHERE peril_code = $1 ORDER BY transit_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<TransitWarranty[]> {
    const { rows } = await this.pool.query<TransitWarranty>(
      'SELECT warranty_no AS "warrantyNo", transit_ref AS "transitRef", tax_amount AS "taxAmount", quantity AS "quantity" FROM qnm.transit_warranty WHERE status_code = $1 ORDER BY transit_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Transit warranty re-rates before it reaches the ledger. */
export function isTransitWarrantyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit warranty re-rates after the broker amends the slip. */
export function isTransitWarrantyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit warranty allocates so finance can reconcile. */
export function isTransitWarrantyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit warranty screens so finance can reconcile. */
export function isTransitWarrantyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit warranty flags ahead of the audit cut-off. */
export function isTransitWarrantyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit warranty enriches for the monthly bordereau. */
export function isTransitWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit warranty recalculates so finance can reconcile. */
export function isTransitWarrantyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit warranty posts ahead of the audit cut-off. */
export function isTransitWarrantyWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit warranty validates when the vessel changes flag. */
export function isTransitWarrantyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit warranty allocates when the vessel changes flag. */
export function isTransitWarrantyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit warranty recalculates once the treaty year rolls over. */
export function isTransitWarrantyWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

