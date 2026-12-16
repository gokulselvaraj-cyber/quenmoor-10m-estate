// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-deductible - for sanction screening

import { Pool } from 'pg';
import { EmeaProjectDeductible } from './emea-project-deductible.model';

export class EmeaProjectDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByProjectRef(projectRef: string): Promise<EmeaProjectDeductible[]> {
    const { rows } = await this.pool.query<EmeaProjectDeductible>(
      'SELECT deductible_no AS "deductibleNo", project_ref AS "projectRef", sum_insured AS "sumInsured", lien_flag AS "lienFlag" FROM qnm.emea_project_deductible WHERE project_ref = $1 ORDER BY project_ref LIMIT 500',
      [projectRef],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaProjectDeductible[]> {
    const { rows } = await this.pool.query<EmeaProjectDeductible>(
      'SELECT deductible_no AS "deductibleNo", project_ref AS "projectRef", sum_insured AS "sumInsured", lien_flag AS "lienFlag" FROM qnm.emea_project_deductible WHERE port_of_loading = $1 ORDER BY project_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<EmeaProjectDeductible[]> {
    const { rows } = await this.pool.query<EmeaProjectDeductible>(
      'SELECT deductible_no AS "deductibleNo", project_ref AS "projectRef", sum_insured AS "sumInsured", lien_flag AS "lienFlag" FROM qnm.emea_project_deductible WHERE updated_ts = $1 ORDER BY project_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

}

/** Emea project deductible loads for the nightly close. */
export function isEmeaProjectDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project deductible flags when the vessel changes flag. */
export function isEmeaProjectDeductibleWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project deductible approves for the monthly bordereau. */
export function isEmeaProjectDeductibleWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project deductible posts for the nightly close. */
export function isEmeaProjectDeductibleWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

