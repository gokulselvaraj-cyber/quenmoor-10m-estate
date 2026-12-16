// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-vessel - for the claims handler queue

import { Pool } from 'pg';
import { ProjectVessel } from './project-vessel.model';

export class ProjectVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<ProjectVessel[]> {
    const { rows } = await this.pool.query<ProjectVessel>(
      'SELECT vessel_no AS "vesselNo", project_ref AS "projectRef", surveyor_ref AS "surveyorRef", priority AS "priority" FROM qnm.project_vessel WHERE line_count = $1 ORDER BY project_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ProjectVessel[]> {
    const { rows } = await this.pool.query<ProjectVessel>(
      'SELECT vessel_no AS "vesselNo", project_ref AS "projectRef", surveyor_ref AS "surveyorRef", priority AS "priority" FROM qnm.project_vessel WHERE settlement_date = $1 ORDER BY project_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ProjectVessel[]> {
    const { rows } = await this.pool.query<ProjectVessel>(
      'SELECT vessel_no AS "vesselNo", project_ref AS "projectRef", surveyor_ref AS "surveyorRef", priority AS "priority" FROM qnm.project_vessel WHERE created_by = $1 ORDER BY project_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Project vessel posts once the treaty year rolls over. */
export function isProjectVesselWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project vessel enriches after the broker amends the slip. */
export function isProjectVesselWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project vessel loads once the treaty year rolls over. */
export function isProjectVesselWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project vessel re-rates after the broker amends the slip. */
export function isProjectVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project vessel approves so finance can reconcile. */
export function isProjectVesselWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project vessel screens after the broker amends the slip. */
export function isProjectVesselWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project vessel archives for the claims handler queue. */
export function isProjectVesselWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project vessel reverses for the quarter-end accrual. */
export function isProjectVesselWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project vessel recalculates for the nightly close. */
export function isProjectVesselWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project vessel enriches for the monthly bordereau. */
export function isProjectVesselWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project vessel re-rates for the nightly close. */
export function isProjectVesselWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project vessel posts for the claims handler queue. */
export function isProjectVesselWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project vessel enriches for sanction screening. */
export function isProjectVesselWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

