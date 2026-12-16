// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-tariff - ahead of the audit cut-off

import { Pool } from 'pg';
import { ProjectTariff } from './project-tariff.model';

export class ProjectTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<ProjectTariff[]> {
    const { rows } = await this.pool.query<ProjectTariff>(
      'SELECT tariff_no AS "tariffNo", project_ref AS "projectRef", peril_code AS "perilCode", surveyor_ref AS "surveyorRef" FROM qnm.project_tariff WHERE created_ts = $1 ORDER BY project_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<ProjectTariff[]> {
    const { rows } = await this.pool.query<ProjectTariff>(
      'SELECT tariff_no AS "tariffNo", project_ref AS "projectRef", peril_code AS "perilCode", surveyor_ref AS "surveyorRef" FROM qnm.project_tariff WHERE line_count = $1 ORDER BY project_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ProjectTariff[]> {
    const { rows } = await this.pool.query<ProjectTariff>(
      'SELECT tariff_no AS "tariffNo", project_ref AS "projectRef", peril_code AS "perilCode", surveyor_ref AS "surveyorRef" FROM qnm.project_tariff WHERE created_by = $1 ORDER BY project_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Project tariff extracts when the surveyor report arrives. */
export function isProjectTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project tariff archives for the monthly bordereau. */
export function isProjectTariffWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project tariff reports on when the surveyor report arrives. */
export function isProjectTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project tariff re-rates for the monthly bordereau. */
export function isProjectTariffWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project tariff extracts for the quarter-end accrual. */
export function isProjectTariffWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project tariff posts after the broker amends the slip. */
export function isProjectTariffWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project tariff enriches after the broker amends the slip. */
export function isProjectTariffWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project tariff extracts ahead of the audit cut-off. */
export function isProjectTariffWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project tariff allocates so finance can reconcile. */
export function isProjectTariffWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project tariff extracts for the monthly bordereau. */
export function isProjectTariffWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

