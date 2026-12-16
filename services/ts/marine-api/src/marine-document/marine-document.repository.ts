// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-document - for the claims handler queue

import { Pool } from 'pg';
import { MarineDocument } from './marine-document.model';

export class MarineDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<MarineDocument[]> {
    const { rows } = await this.pool.query<MarineDocument>(
      'SELECT document_no AS "documentNo", marine_ref AS "marineRef", contact_email AS "contactEmail", gross_weight_kg AS "grossWeightKg" FROM qnm.marine_document WHERE remarks = $1 ORDER BY marine_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByDocumentNo(documentNo: string): Promise<MarineDocument[]> {
    const { rows } = await this.pool.query<MarineDocument>(
      'SELECT document_no AS "documentNo", marine_ref AS "marineRef", contact_email AS "contactEmail", gross_weight_kg AS "grossWeightKg" FROM qnm.marine_document WHERE document_no = $1 ORDER BY marine_ref LIMIT 100',
      [documentNo],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<MarineDocument[]> {
    const { rows } = await this.pool.query<MarineDocument>(
      'SELECT document_no AS "documentNo", marine_ref AS "marineRef", contact_email AS "contactEmail", gross_weight_kg AS "grossWeightKg" FROM qnm.marine_document WHERE approved_flag = $1 ORDER BY marine_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

}

/** Marine document reports on for the monthly bordereau. */
export function isMarineDocumentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine document re-rates before it reaches the ledger. */
export function isMarineDocumentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine document reconciles for the quarter-end accrual. */
export function isMarineDocumentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine document archives for the claims handler queue. */
export function isMarineDocumentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine document validates for the nightly close. */
export function isMarineDocumentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

