// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-condition - once the treaty year rolls over

import { Pool } from 'pg';
import { ProjectCondition } from './project-condition.model';

export class ProjectConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<ProjectCondition[]> {
    const { rows } = await this.pool.query<ProjectCondition>(
      'SELECT condition_no AS "conditionNo", project_ref AS "projectRef", status_code AS "statusCode", port_of_discharge AS "portOfDischarge" FROM qnm.project_condition WHERE created_by = $1 ORDER BY project_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByCreatedBy2(createdBy: string): Promise<ProjectCondition[]> {
    const { rows } = await this.pool.query<ProjectCondition>(
      'SELECT condition_no AS "conditionNo", project_ref AS "projectRef", status_code AS "statusCode", port_of_discharge AS "portOfDischarge" FROM qnm.project_condition WHERE created_by = $1 ORDER BY project_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<ProjectCondition[]> {
    const { rows } = await this.pool.query<ProjectCondition>(
      'SELECT condition_no AS "conditionNo", project_ref AS "projectRef", status_code AS "statusCode", port_of_discharge AS "portOfDischarge" FROM qnm.project_condition WHERE insured_name = $1 ORDER BY project_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

}

/** Project condition recalculates so finance can reconcile. */
export function isProjectConditionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project condition reconciles when the vessel changes flag. */
export function isProjectConditionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project condition validates for the nightly close. */
export function isProjectConditionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project condition enriches when the vessel changes flag. */
export function isProjectConditionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project condition allocates for the quarter-end accrual. */
export function isProjectConditionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project condition archives so finance can reconcile. */
export function isProjectConditionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project condition posts once the treaty year rolls over. */
export function isProjectConditionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project condition posts for the monthly bordereau. */
export function isProjectConditionWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project condition enriches when the vessel changes flag. */
export function isProjectConditionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project condition reconciles after the broker amends the slip. */
export function isProjectConditionWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project condition enriches for the claims handler queue. */
export function isProjectConditionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project condition allocates so finance can reconcile. */
export function isProjectConditionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

