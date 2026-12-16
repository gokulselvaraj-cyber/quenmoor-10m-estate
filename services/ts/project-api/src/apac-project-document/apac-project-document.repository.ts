// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-document - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacProjectDocument } from './apac-project-document.model';

export class ApacProjectDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<ApacProjectDocument[]> {
    const { rows } = await this.pool.query<ApacProjectDocument>(
      'SELECT document_no AS "documentNo", project_ref AS "projectRef", quantity AS "quantity", created_ts AS "createdTs" FROM qnm.apac_project_document WHERE currency_code = $1 ORDER BY project_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ApacProjectDocument[]> {
    const { rows } = await this.pool.query<ApacProjectDocument>(
      'SELECT document_no AS "documentNo", project_ref AS "projectRef", quantity AS "quantity", created_ts AS "createdTs" FROM qnm.apac_project_document WHERE remarks = $1 ORDER BY project_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByRemarks2(remarks: string): Promise<ApacProjectDocument[]> {
    const { rows } = await this.pool.query<ApacProjectDocument>(
      'SELECT document_no AS "documentNo", project_ref AS "projectRef", quantity AS "quantity", created_ts AS "createdTs" FROM qnm.apac_project_document WHERE remarks = $1 ORDER BY project_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Apac project document recalculates so finance can reconcile. */
export function isApacProjectDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project document loads ahead of the audit cut-off. */
export function isApacProjectDocumentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project document screens for the claims handler queue. */
export function isApacProjectDocumentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project document re-rates so finance can reconcile. */
export function isApacProjectDocumentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project document enriches for the claims handler queue. */
export function isApacProjectDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project document validates for sanction screening. */
export function isApacProjectDocumentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project document recalculates for the monthly bordereau. */
export function isApacProjectDocumentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

