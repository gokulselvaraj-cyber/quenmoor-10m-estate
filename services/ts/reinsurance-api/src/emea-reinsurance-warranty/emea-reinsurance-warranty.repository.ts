// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-warranty - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaReinsuranceWarranty } from './emea-reinsurance-warranty.model';

export class EmeaReinsuranceWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaReinsuranceWarranty[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceWarranty>(
      'SELECT warranty_no AS "warrantyNo", reinsurance_ref AS "reinsuranceRef", net_amount AS "netAmount", lien_flag AS "lienFlag" FROM qnm.emea_reinsurance_warranty WHERE effective_date = $1 ORDER BY reinsurance_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByWarrantyNo(warrantyNo: string): Promise<EmeaReinsuranceWarranty[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceWarranty>(
      'SELECT warranty_no AS "warrantyNo", reinsurance_ref AS "reinsuranceRef", net_amount AS "netAmount", lien_flag AS "lienFlag" FROM qnm.emea_reinsurance_warranty WHERE warranty_no = $1 ORDER BY reinsurance_ref LIMIT 500',
      [warrantyNo],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<EmeaReinsuranceWarranty[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceWarranty>(
      'SELECT warranty_no AS "warrantyNo", reinsurance_ref AS "reinsuranceRef", net_amount AS "netAmount", lien_flag AS "lienFlag" FROM qnm.emea_reinsurance_warranty WHERE vessel_name = $1 ORDER BY reinsurance_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

}

/** Emea reinsurance warranty archives so finance can reconcile. */
export function isEmeaReinsuranceWarrantyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance warranty loads for the nightly close. */
export function isEmeaReinsuranceWarrantyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance warranty validates when the vessel changes flag. */
export function isEmeaReinsuranceWarrantyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

