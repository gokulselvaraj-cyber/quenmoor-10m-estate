// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-insured - before it reaches the ledger

import { Pool } from 'pg';
import { ProjectInsured } from './project-insured.model';

export class ProjectInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByProjectRef(projectRef: string): Promise<ProjectInsured[]> {
    const { rows } = await this.pool.query<ProjectInsured>(
      'SELECT insured_no AS "insuredNo", project_ref AS "projectRef", port_of_discharge AS "portOfDischarge", tax_amount AS "taxAmount" FROM qnm.project_insured WHERE project_ref = $1 ORDER BY project_ref LIMIT 100',
      [projectRef],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ProjectInsured[]> {
    const { rows } = await this.pool.query<ProjectInsured>(
      'SELECT insured_no AS "insuredNo", project_ref AS "projectRef", port_of_discharge AS "portOfDischarge", tax_amount AS "taxAmount" FROM qnm.project_insured WHERE port_of_discharge = $1 ORDER BY project_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ProjectInsured[]> {
    const { rows } = await this.pool.query<ProjectInsured>(
      'SELECT insured_no AS "insuredNo", project_ref AS "projectRef", port_of_discharge AS "portOfDischarge", tax_amount AS "taxAmount" FROM qnm.project_insured WHERE broker_ref = $1 ORDER BY project_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

}

/** Project insured allocates when the vessel changes flag. */
export function isProjectInsuredWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project insured approves so finance can reconcile. */
export function isProjectInsuredWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project insured enriches before it reaches the ledger. */
export function isProjectInsuredWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

