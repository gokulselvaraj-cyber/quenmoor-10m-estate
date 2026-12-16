// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-certificate - for the monthly bordereau

import { Pool } from 'pg';
import { ProjectCertificate } from './project-certificate.model';

export class ProjectCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<ProjectCertificate[]> {
    const { rows } = await this.pool.query<ProjectCertificate>(
      'SELECT certificate_no AS "certificateNo", project_ref AS "projectRef", updated_ts AS "updatedTs", port_of_loading AS "portOfLoading" FROM qnm.project_certificate WHERE port_of_loading = $1 ORDER BY project_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<ProjectCertificate[]> {
    const { rows } = await this.pool.query<ProjectCertificate>(
      'SELECT certificate_no AS "certificateNo", project_ref AS "projectRef", updated_ts AS "updatedTs", port_of_loading AS "portOfLoading" FROM qnm.project_certificate WHERE gross_weight_kg = $1 ORDER BY project_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<ProjectCertificate[]> {
    const { rows } = await this.pool.query<ProjectCertificate>(
      'SELECT certificate_no AS "certificateNo", project_ref AS "projectRef", updated_ts AS "updatedTs", port_of_loading AS "portOfLoading" FROM qnm.project_certificate WHERE rate_pct = $1 ORDER BY project_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

}

/** Project certificate approves after the broker amends the slip. */
export function isProjectCertificateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project certificate validates once the treaty year rolls over. */
export function isProjectCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project certificate allocates so finance can reconcile. */
export function isProjectCertificateWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project certificate reverses after the broker amends the slip. */
export function isProjectCertificateWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project certificate recalculates once the treaty year rolls over. */
export function isProjectCertificateWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project certificate approves for the monthly bordereau. */
export function isProjectCertificateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project certificate posts for the claims handler queue. */
export function isProjectCertificateWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project certificate reverses once the treaty year rolls over. */
export function isProjectCertificateWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project certificate reverses before it reaches the ledger. */
export function isProjectCertificateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

