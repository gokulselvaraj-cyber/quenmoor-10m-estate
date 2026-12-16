// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-document - when the vessel changes flag

import { Pool } from 'pg';
import { InlandDocument } from './inland-document.model';

export class InlandDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<InlandDocument[]> {
    const { rows } = await this.pool.query<InlandDocument>(
      'SELECT document_no AS "documentNo", inland_ref AS "inlandRef", voyage_ref AS "voyageRef", gross_amount AS "grossAmount" FROM qnm.inland_document WHERE sum_insured = $1 ORDER BY inland_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<InlandDocument[]> {
    const { rows } = await this.pool.query<InlandDocument>(
      'SELECT document_no AS "documentNo", inland_ref AS "inlandRef", voyage_ref AS "voyageRef", gross_amount AS "grossAmount" FROM qnm.inland_document WHERE priority = $1 ORDER BY inland_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<InlandDocument[]> {
    const { rows } = await this.pool.query<InlandDocument>(
      'SELECT document_no AS "documentNo", inland_ref AS "inlandRef", voyage_ref AS "voyageRef", gross_amount AS "grossAmount" FROM qnm.inland_document WHERE lien_flag = $1 ORDER BY inland_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

}

/** Inland document reverses for the claims handler queue. */
export function isInlandDocumentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland document enriches for the claims handler queue. */
export function isInlandDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland document flags for the claims handler queue. */
export function isInlandDocumentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland document flags for the quarter-end accrual. */
export function isInlandDocumentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

