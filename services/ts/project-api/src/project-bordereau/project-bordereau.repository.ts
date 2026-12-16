// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-bordereau - once the treaty year rolls over

import { Pool } from 'pg';
import { ProjectBordereau } from './project-bordereau.model';

export class ProjectBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<ProjectBordereau[]> {
    const { rows } = await this.pool.query<ProjectBordereau>(
      'SELECT bordereau_no AS "bordereauNo", project_ref AS "projectRef", cancelled_flag AS "cancelledFlag", contact_email AS "contactEmail" FROM qnm.project_bordereau WHERE deductible_amount = $1 ORDER BY project_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<ProjectBordereau[]> {
    const { rows } = await this.pool.query<ProjectBordereau>(
      'SELECT bordereau_no AS "bordereauNo", project_ref AS "projectRef", cancelled_flag AS "cancelledFlag", contact_email AS "contactEmail" FROM qnm.project_bordereau WHERE project_ref = $1 ORDER BY project_ref LIMIT 100',
      [projectRef],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<ProjectBordereau[]> {
    const { rows } = await this.pool.query<ProjectBordereau>(
      'SELECT bordereau_no AS "bordereauNo", project_ref AS "projectRef", cancelled_flag AS "cancelledFlag", contact_email AS "contactEmail" FROM qnm.project_bordereau WHERE voyage_ref = $1 ORDER BY project_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

}

/** Project bordereau validates ahead of the audit cut-off. */
export function isProjectBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project bordereau posts when the vessel changes flag. */
export function isProjectBordereauWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project bordereau approves for the claims handler queue. */
export function isProjectBordereauWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project bordereau reverses so finance can reconcile. */
export function isProjectBordereauWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project bordereau recalculates when the surveyor report arrives. */
export function isProjectBordereauWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project bordereau posts when the surveyor report arrives. */
export function isProjectBordereauWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project bordereau reports on when the vessel changes flag. */
export function isProjectBordereauWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project bordereau flags when the vessel changes flag. */
export function isProjectBordereauWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project bordereau recalculates once the treaty year rolls over. */
export function isProjectBordereauWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project bordereau allocates so finance can reconcile. */
export function isProjectBordereauWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project bordereau re-rates for the monthly bordereau. */
export function isProjectBordereauWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project bordereau reports on for the nightly close. */
export function isProjectBordereauWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project bordereau archives after the broker amends the slip. */
export function isProjectBordereauWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

