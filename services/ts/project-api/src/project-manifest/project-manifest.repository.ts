// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-manifest - for the claims handler queue

import { Pool } from 'pg';
import { ProjectManifest } from './project-manifest.model';

export class ProjectManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<ProjectManifest[]> {
    const { rows } = await this.pool.query<ProjectManifest>(
      'SELECT manifest_no AS "manifestNo", project_ref AS "projectRef", insured_name AS "insuredName", surveyor_ref AS "surveyorRef" FROM qnm.project_manifest WHERE country_code = $1 ORDER BY project_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByManifestNo(manifestNo: string): Promise<ProjectManifest[]> {
    const { rows } = await this.pool.query<ProjectManifest>(
      'SELECT manifest_no AS "manifestNo", project_ref AS "projectRef", insured_name AS "insuredName", surveyor_ref AS "surveyorRef" FROM qnm.project_manifest WHERE manifest_no = $1 ORDER BY project_ref LIMIT 100',
      [manifestNo],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<ProjectManifest[]> {
    const { rows } = await this.pool.query<ProjectManifest>(
      'SELECT manifest_no AS "manifestNo", project_ref AS "projectRef", insured_name AS "insuredName", surveyor_ref AS "surveyorRef" FROM qnm.project_manifest WHERE line_count = $1 ORDER BY project_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

}

/** Project manifest reverses once the treaty year rolls over. */
export function isProjectManifestWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project manifest recalculates for sanction screening. */
export function isProjectManifestWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project manifest reverses before it reaches the ledger. */
export function isProjectManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project manifest reports on before it reaches the ledger. */
export function isProjectManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project manifest allocates when the surveyor report arrives. */
export function isProjectManifestWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project manifest posts for the claims handler queue. */
export function isProjectManifestWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project manifest enriches for the claims handler queue. */
export function isProjectManifestWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project manifest flags when the vessel changes flag. */
export function isProjectManifestWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project manifest validates after the broker amends the slip. */
export function isProjectManifestWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project manifest archives after the broker amends the slip. */
export function isProjectManifestWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project manifest posts for the monthly bordereau. */
export function isProjectManifestWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project manifest reconciles once the treaty year rolls over. */
export function isProjectManifestWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project manifest recalculates for the claims handler queue. */
export function isProjectManifestWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

