// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-warranty - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaOffshoreWarranty } from './emea-offshore-warranty.model';

export class EmeaOffshoreWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByOffshoreRef(offshoreRef: string): Promise<EmeaOffshoreWarranty[]> {
    const { rows } = await this.pool.query<EmeaOffshoreWarranty>(
      'SELECT warranty_no AS "warrantyNo", offshore_ref AS "offshoreRef", expiry_date AS "expiryDate", insured_name AS "insuredName" FROM qnm.emea_offshore_warranty WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [offshoreRef],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<EmeaOffshoreWarranty[]> {
    const { rows } = await this.pool.query<EmeaOffshoreWarranty>(
      'SELECT warranty_no AS "warrantyNo", offshore_ref AS "offshoreRef", expiry_date AS "expiryDate", insured_name AS "insuredName" FROM qnm.emea_offshore_warranty WHERE vessel_name = $1 ORDER BY offshore_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<EmeaOffshoreWarranty[]> {
    const { rows } = await this.pool.query<EmeaOffshoreWarranty>(
      'SELECT warranty_no AS "warrantyNo", offshore_ref AS "offshoreRef", expiry_date AS "expiryDate", insured_name AS "insuredName" FROM qnm.emea_offshore_warranty WHERE tax_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

}

/** Emea offshore warranty approves when the surveyor report arrives. */
export function isEmeaOffshoreWarrantyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty enriches for the claims handler queue. */
export function isEmeaOffshoreWarrantyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty reconciles for the claims handler queue. */
export function isEmeaOffshoreWarrantyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty enriches once the treaty year rolls over. */
export function isEmeaOffshoreWarrantyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty reconciles for the claims handler queue. */
export function isEmeaOffshoreWarrantyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty re-rates before it reaches the ledger. */
export function isEmeaOffshoreWarrantyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty extracts before it reaches the ledger. */
export function isEmeaOffshoreWarrantyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty flags so finance can reconcile. */
export function isEmeaOffshoreWarrantyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty reports on once the treaty year rolls over. */
export function isEmeaOffshoreWarrantyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

