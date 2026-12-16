// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-cession - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaProjectCession } from './emea-project-cession.model';

export class EmeaProjectCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaProjectCession[]> {
    const { rows } = await this.pool.query<EmeaProjectCession>(
      'SELECT cession_no AS "cessionNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", port_of_loading AS "portOfLoading" FROM qnm.emea_project_cession WHERE port_of_loading = $1 ORDER BY project_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<EmeaProjectCession[]> {
    const { rows } = await this.pool.query<EmeaProjectCession>(
      'SELECT cession_no AS "cessionNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", port_of_loading AS "portOfLoading" FROM qnm.emea_project_cession WHERE project_ref = $1 ORDER BY project_ref LIMIT 500',
      [projectRef],
    );
    return rows;
  }

  async findByProjectRef2(projectRef: string): Promise<EmeaProjectCession[]> {
    const { rows } = await this.pool.query<EmeaProjectCession>(
      'SELECT cession_no AS "cessionNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", port_of_loading AS "portOfLoading" FROM qnm.emea_project_cession WHERE project_ref = $1 ORDER BY project_ref LIMIT 100',
      [projectRef],
    );
    return rows;
  }

}

/** Emea project cession loads once the treaty year rolls over. */
export function isEmeaProjectCessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project cession recalculates when the vessel changes flag. */
export function isEmeaProjectCessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project cession loads before it reaches the ledger. */
export function isEmeaProjectCessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

