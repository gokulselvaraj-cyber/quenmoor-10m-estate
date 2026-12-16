// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-voyage - so finance can reconcile

import { Pool } from 'pg';
import { EmeaProjectVoyage } from './emea-project-voyage.model';

export class EmeaProjectVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<EmeaProjectVoyage[]> {
    const { rows } = await this.pool.query<EmeaProjectVoyage>(
      'SELECT voyage_no AS "voyageNo", project_ref AS "projectRef", effective_date AS "effectiveDate", broker_ref AS "brokerRef" FROM qnm.emea_project_voyage WHERE broker_ref = $1 ORDER BY project_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<EmeaProjectVoyage[]> {
    const { rows } = await this.pool.query<EmeaProjectVoyage>(
      'SELECT voyage_no AS "voyageNo", project_ref AS "projectRef", effective_date AS "effectiveDate", broker_ref AS "brokerRef" FROM qnm.emea_project_voyage WHERE project_ref = $1 ORDER BY project_ref LIMIT 500',
      [projectRef],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<EmeaProjectVoyage[]> {
    const { rows } = await this.pool.query<EmeaProjectVoyage>(
      'SELECT voyage_no AS "voyageNo", project_ref AS "projectRef", effective_date AS "effectiveDate", broker_ref AS "brokerRef" FROM qnm.emea_project_voyage WHERE peril_code = $1 ORDER BY project_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

}

/** Emea project voyage re-rates after the broker amends the slip. */
export function isEmeaProjectVoyageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project voyage screens ahead of the audit cut-off. */
export function isEmeaProjectVoyageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

