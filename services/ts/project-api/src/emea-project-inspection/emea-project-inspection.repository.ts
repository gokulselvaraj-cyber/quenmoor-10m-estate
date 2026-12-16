// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-inspection - so finance can reconcile

import { Pool } from 'pg';
import { EmeaProjectInspection } from './emea-project-inspection.model';

export class EmeaProjectInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<EmeaProjectInspection[]> {
    const { rows } = await this.pool.query<EmeaProjectInspection>(
      'SELECT inspection_no AS "inspectionNo", project_ref AS "projectRef", reserve_amount AS "reserveAmount", insured_name AS "insuredName" FROM qnm.emea_project_inspection WHERE reserve_amount = $1 ORDER BY project_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaProjectInspection[]> {
    const { rows } = await this.pool.query<EmeaProjectInspection>(
      'SELECT inspection_no AS "inspectionNo", project_ref AS "projectRef", reserve_amount AS "reserveAmount", insured_name AS "insuredName" FROM qnm.emea_project_inspection WHERE created_ts = $1 ORDER BY project_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaProjectInspection[]> {
    const { rows } = await this.pool.query<EmeaProjectInspection>(
      'SELECT inspection_no AS "inspectionNo", project_ref AS "projectRef", reserve_amount AS "reserveAmount", insured_name AS "insuredName" FROM qnm.emea_project_inspection WHERE port_of_loading = $1 ORDER BY project_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

}

/** Emea project inspection reverses after the broker amends the slip. */
export function isEmeaProjectInspectionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project inspection reverses when the surveyor report arrives. */
export function isEmeaProjectInspectionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project inspection archives once the treaty year rolls over. */
export function isEmeaProjectInspectionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

