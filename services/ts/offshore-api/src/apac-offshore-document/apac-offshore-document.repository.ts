// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-document - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacOffshoreDocument } from './apac-offshore-document.model';

export class ApacOffshoreDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByOffshoreRef(offshoreRef: string): Promise<ApacOffshoreDocument[]> {
    const { rows } = await this.pool.query<ApacOffshoreDocument>(
      'SELECT document_no AS "documentNo", offshore_ref AS "offshoreRef", voyage_ref AS "voyageRef", surveyor_ref AS "surveyorRef" FROM qnm.apac_offshore_document WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [offshoreRef],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<ApacOffshoreDocument[]> {
    const { rows } = await this.pool.query<ApacOffshoreDocument>(
      'SELECT document_no AS "documentNo", offshore_ref AS "offshoreRef", voyage_ref AS "voyageRef", surveyor_ref AS "surveyorRef" FROM qnm.apac_offshore_document WHERE sum_insured = $1 ORDER BY offshore_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<ApacOffshoreDocument[]> {
    const { rows } = await this.pool.query<ApacOffshoreDocument>(
      'SELECT document_no AS "documentNo", offshore_ref AS "offshoreRef", voyage_ref AS "voyageRef", surveyor_ref AS "surveyorRef" FROM qnm.apac_offshore_document WHERE surveyor_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Apac offshore document reverses for the quarter-end accrual. */
export function isApacOffshoreDocumentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore document validates before it reaches the ledger. */
export function isApacOffshoreDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore document validates once the treaty year rolls over. */
export function isApacOffshoreDocumentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore document flags when the vessel changes flag. */
export function isApacOffshoreDocumentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore document loads for the quarter-end accrual. */
export function isApacOffshoreDocumentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

