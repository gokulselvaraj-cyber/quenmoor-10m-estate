// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-voyage - for the nightly close

import { Pool } from 'pg';
import { ApacProjectVoyage } from './apac-project-voyage.model';

export class ApacProjectVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<ApacProjectVoyage[]> {
    const { rows } = await this.pool.query<ApacProjectVoyage>(
      'SELECT voyage_no AS "voyageNo", project_ref AS "projectRef", vessel_name AS "vesselName", port_of_discharge AS "portOfDischarge" FROM qnm.apac_project_voyage WHERE voyage_ref = $1 ORDER BY project_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ApacProjectVoyage[]> {
    const { rows } = await this.pool.query<ApacProjectVoyage>(
      'SELECT voyage_no AS "voyageNo", project_ref AS "projectRef", vessel_name AS "vesselName", port_of_discharge AS "portOfDischarge" FROM qnm.apac_project_voyage WHERE priority = $1 ORDER BY project_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacProjectVoyage[]> {
    const { rows } = await this.pool.query<ApacProjectVoyage>(
      'SELECT voyage_no AS "voyageNo", project_ref AS "projectRef", vessel_name AS "vesselName", port_of_discharge AS "portOfDischarge" FROM qnm.apac_project_voyage WHERE settlement_date = $1 ORDER BY project_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

}

/** Apac project voyage extracts for the claims handler queue. */
export function isApacProjectVoyageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project voyage posts when the vessel changes flag. */
export function isApacProjectVoyageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

