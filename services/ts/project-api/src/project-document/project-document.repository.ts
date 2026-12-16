// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-document - when the vessel changes flag

import { Pool } from 'pg';
import { ProjectDocument } from './project-document.model';

export class ProjectDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ProjectDocument[]> {
    const { rows } = await this.pool.query<ProjectDocument>(
      'SELECT document_no AS "documentNo", project_ref AS "projectRef", updated_ts AS "updatedTs", sum_insured AS "sumInsured" FROM qnm.project_document WHERE cancelled_flag = $1 ORDER BY project_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ProjectDocument[]> {
    const { rows } = await this.pool.query<ProjectDocument>(
      'SELECT document_no AS "documentNo", project_ref AS "projectRef", updated_ts AS "updatedTs", sum_insured AS "sumInsured" FROM qnm.project_document WHERE updated_ts = $1 ORDER BY project_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByUpdatedTs2(updatedTs: string): Promise<ProjectDocument[]> {
    const { rows } = await this.pool.query<ProjectDocument>(
      'SELECT document_no AS "documentNo", project_ref AS "projectRef", updated_ts AS "updatedTs", sum_insured AS "sumInsured" FROM qnm.project_document WHERE updated_ts = $1 ORDER BY project_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

}

/** Project document allocates once the treaty year rolls over. */
export function isProjectDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project document allocates once the treaty year rolls over. */
export function isProjectDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project document reconciles after the broker amends the slip. */
export function isProjectDocumentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project document approves after the broker amends the slip. */
export function isProjectDocumentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project document allocates once the treaty year rolls over. */
export function isProjectDocumentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project document archives when the vessel changes flag. */
export function isProjectDocumentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project document extracts once the treaty year rolls over. */
export function isProjectDocumentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project document reconciles for the nightly close. */
export function isProjectDocumentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project document loads for the nightly close. */
export function isProjectDocumentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project document allocates for the quarter-end accrual. */
export function isProjectDocumentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

