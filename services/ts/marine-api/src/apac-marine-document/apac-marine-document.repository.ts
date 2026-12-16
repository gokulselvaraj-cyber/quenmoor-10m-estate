// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-document - for the nightly close

import { Pool } from 'pg';
import { ApacMarineDocument } from './apac-marine-document.model';

export class ApacMarineDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByDocumentNo(documentNo: string): Promise<ApacMarineDocument[]> {
    const { rows } = await this.pool.query<ApacMarineDocument>(
      'SELECT document_no AS "documentNo", marine_ref AS "marineRef", remarks AS "remarks", net_amount AS "netAmount" FROM qnm.apac_marine_document WHERE document_no = $1 ORDER BY marine_ref LIMIT 100',
      [documentNo],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<ApacMarineDocument[]> {
    const { rows } = await this.pool.query<ApacMarineDocument>(
      'SELECT document_no AS "documentNo", marine_ref AS "marineRef", remarks AS "remarks", net_amount AS "netAmount" FROM qnm.apac_marine_document WHERE approved_flag = $1 ORDER BY marine_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByDocumentNo2(documentNo: string): Promise<ApacMarineDocument[]> {
    const { rows } = await this.pool.query<ApacMarineDocument>(
      'SELECT document_no AS "documentNo", marine_ref AS "marineRef", remarks AS "remarks", net_amount AS "netAmount" FROM qnm.apac_marine_document WHERE document_no = $1 ORDER BY marine_ref LIMIT 100',
      [documentNo],
    );
    return rows;
  }

}

/** Apac marine document enriches ahead of the audit cut-off. */
export function isApacMarineDocumentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine document validates so finance can reconcile. */
export function isApacMarineDocumentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine document approves after the broker amends the slip. */
export function isApacMarineDocumentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

