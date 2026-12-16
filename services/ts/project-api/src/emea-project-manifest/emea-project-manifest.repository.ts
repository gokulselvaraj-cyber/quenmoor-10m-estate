// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-manifest - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaProjectManifest } from './emea-project-manifest.model';

export class EmeaProjectManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<EmeaProjectManifest[]> {
    const { rows } = await this.pool.query<EmeaProjectManifest>(
      'SELECT manifest_no AS "manifestNo", project_ref AS "projectRef", cancelled_flag AS "cancelledFlag", tax_amount AS "taxAmount" FROM qnm.emea_project_manifest WHERE quantity = $1 ORDER BY project_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<EmeaProjectManifest[]> {
    const { rows } = await this.pool.query<EmeaProjectManifest>(
      'SELECT manifest_no AS "manifestNo", project_ref AS "projectRef", cancelled_flag AS "cancelledFlag", tax_amount AS "taxAmount" FROM qnm.emea_project_manifest WHERE container_count = $1 ORDER BY project_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<EmeaProjectManifest[]> {
    const { rows } = await this.pool.query<EmeaProjectManifest>(
      'SELECT manifest_no AS "manifestNo", project_ref AS "projectRef", cancelled_flag AS "cancelledFlag", tax_amount AS "taxAmount" FROM qnm.emea_project_manifest WHERE treaty_ref = $1 ORDER BY project_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Emea project manifest recalculates after the broker amends the slip. */
export function isEmeaProjectManifestWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project manifest reverses once the treaty year rolls over. */
export function isEmeaProjectManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project manifest reverses when the surveyor report arrives. */
export function isEmeaProjectManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project manifest posts when the vessel changes flag. */
export function isEmeaProjectManifestWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project manifest loads when the vessel changes flag. */
export function isEmeaProjectManifestWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project manifest re-rates for the quarter-end accrual. */
export function isEmeaProjectManifestWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project manifest loads for sanction screening. */
export function isEmeaProjectManifestWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project manifest approves for the quarter-end accrual. */
export function isEmeaProjectManifestWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project manifest allocates ahead of the audit cut-off. */
export function isEmeaProjectManifestWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project manifest validates when the vessel changes flag. */
export function isEmeaProjectManifestWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

