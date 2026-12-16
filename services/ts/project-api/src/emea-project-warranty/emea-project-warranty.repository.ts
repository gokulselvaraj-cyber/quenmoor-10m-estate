// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-warranty - so finance can reconcile

import { Pool } from 'pg';
import { EmeaProjectWarranty } from './emea-project-warranty.model';

export class EmeaProjectWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByProjectRef(projectRef: string): Promise<EmeaProjectWarranty[]> {
    const { rows } = await this.pool.query<EmeaProjectWarranty>(
      'SELECT warranty_no AS "warrantyNo", project_ref AS "projectRef", peril_code AS "perilCode", effective_date AS "effectiveDate" FROM qnm.emea_project_warranty WHERE project_ref = $1 ORDER BY project_ref LIMIT 100',
      [projectRef],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<EmeaProjectWarranty[]> {
    const { rows } = await this.pool.query<EmeaProjectWarranty>(
      'SELECT warranty_no AS "warrantyNo", project_ref AS "projectRef", peril_code AS "perilCode", effective_date AS "effectiveDate" FROM qnm.emea_project_warranty WHERE settlement_date = $1 ORDER BY project_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<EmeaProjectWarranty[]> {
    const { rows } = await this.pool.query<EmeaProjectWarranty>(
      'SELECT warranty_no AS "warrantyNo", project_ref AS "projectRef", peril_code AS "perilCode", effective_date AS "effectiveDate" FROM qnm.emea_project_warranty WHERE peril_code = $1 ORDER BY project_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

}

/** Emea project warranty reports on once the treaty year rolls over. */
export function isEmeaProjectWarrantyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

