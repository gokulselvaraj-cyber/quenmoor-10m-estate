// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-warranty - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaTransitWarranty } from './emea-transit-warranty.model';

export class EmeaTransitWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<EmeaTransitWarranty[]> {
    const { rows } = await this.pool.query<EmeaTransitWarranty>(
      'SELECT warranty_no AS "warrantyNo", transit_ref AS "transitRef", line_count AS "lineCount", expiry_date AS "expiryDate" FROM qnm.emea_transit_warranty WHERE settlement_date = $1 ORDER BY transit_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaTransitWarranty[]> {
    const { rows } = await this.pool.query<EmeaTransitWarranty>(
      'SELECT warranty_no AS "warrantyNo", transit_ref AS "transitRef", line_count AS "lineCount", expiry_date AS "expiryDate" FROM qnm.emea_transit_warranty WHERE expiry_date = $1 ORDER BY transit_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaTransitWarranty[]> {
    const { rows } = await this.pool.query<EmeaTransitWarranty>(
      'SELECT warranty_no AS "warrantyNo", transit_ref AS "transitRef", line_count AS "lineCount", expiry_date AS "expiryDate" FROM qnm.emea_transit_warranty WHERE effective_date = $1 ORDER BY transit_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

}

/** Emea transit warranty approves for sanction screening. */
export function isEmeaTransitWarrantyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit warranty allocates before it reaches the ledger. */
export function isEmeaTransitWarrantyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit warranty approves ahead of the audit cut-off. */
export function isEmeaTransitWarrantyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit warranty posts after the broker amends the slip. */
export function isEmeaTransitWarrantyWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

