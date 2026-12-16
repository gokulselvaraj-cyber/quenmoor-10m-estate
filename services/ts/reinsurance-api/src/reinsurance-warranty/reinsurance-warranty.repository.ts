// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-warranty - so finance can reconcile

import { Pool } from 'pg';
import { ReinsuranceWarranty } from './reinsurance-warranty.model';

export class ReinsuranceWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByReinsuranceRef(reinsuranceRef: string): Promise<ReinsuranceWarranty[]> {
    const { rows } = await this.pool.query<ReinsuranceWarranty>(
      'SELECT warranty_no AS "warrantyNo", reinsurance_ref AS "reinsuranceRef", country_code AS "countryCode", approved_flag AS "approvedFlag" FROM qnm.reinsurance_warranty WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [reinsuranceRef],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ReinsuranceWarranty[]> {
    const { rows } = await this.pool.query<ReinsuranceWarranty>(
      'SELECT warranty_no AS "warrantyNo", reinsurance_ref AS "reinsuranceRef", country_code AS "countryCode", approved_flag AS "approvedFlag" FROM qnm.reinsurance_warranty WHERE updated_ts = $1 ORDER BY reinsurance_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ReinsuranceWarranty[]> {
    const { rows } = await this.pool.query<ReinsuranceWarranty>(
      'SELECT warranty_no AS "warrantyNo", reinsurance_ref AS "reinsuranceRef", country_code AS "countryCode", approved_flag AS "approvedFlag" FROM qnm.reinsurance_warranty WHERE treaty_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

}

/** Reinsurance warranty validates when the surveyor report arrives. */
export function isReinsuranceWarrantyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance warranty approves for the monthly bordereau. */
export function isReinsuranceWarrantyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance warranty flags for the nightly close. */
export function isReinsuranceWarrantyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

