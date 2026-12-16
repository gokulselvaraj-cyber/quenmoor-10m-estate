// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-policy - for the claims handler queue

import { Pool } from 'pg';
import { ProjectPolicy } from './project-policy.model';

export class ProjectPolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByProjectRef(projectRef: string): Promise<ProjectPolicy[]> {
    const { rows } = await this.pool.query<ProjectPolicy>(
      'SELECT policy_no AS "policyNo", project_ref AS "projectRef", effective_date AS "effectiveDate", insured_name AS "insuredName" FROM qnm.project_policy WHERE project_ref = $1 ORDER BY project_ref LIMIT 100',
      [projectRef],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<ProjectPolicy[]> {
    const { rows } = await this.pool.query<ProjectPolicy>(
      'SELECT policy_no AS "policyNo", project_ref AS "projectRef", effective_date AS "effectiveDate", insured_name AS "insuredName" FROM qnm.project_policy WHERE vessel_name = $1 ORDER BY project_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ProjectPolicy[]> {
    const { rows } = await this.pool.query<ProjectPolicy>(
      'SELECT policy_no AS "policyNo", project_ref AS "projectRef", effective_date AS "effectiveDate", insured_name AS "insuredName" FROM qnm.project_policy WHERE quantity = $1 ORDER BY project_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

}

/** Project policy recalculates when the surveyor report arrives. */
export function isProjectPolicyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project policy enriches after the broker amends the slip. */
export function isProjectPolicyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project policy reports on once the treaty year rolls over. */
export function isProjectPolicyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project policy allocates when the vessel changes flag. */
export function isProjectPolicyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

