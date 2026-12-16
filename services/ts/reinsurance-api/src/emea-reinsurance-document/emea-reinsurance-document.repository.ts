// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-document - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaReinsuranceDocument } from './emea-reinsurance-document.model';

export class EmeaReinsuranceDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByDocumentNo(documentNo: string): Promise<EmeaReinsuranceDocument[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceDocument>(
      'SELECT document_no AS "documentNo", reinsurance_ref AS "reinsuranceRef", voyage_ref AS "voyageRef", deductible_amount AS "deductibleAmount" FROM qnm.emea_reinsurance_document WHERE document_no = $1 ORDER BY reinsurance_ref LIMIT 100',
      [documentNo],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaReinsuranceDocument[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceDocument>(
      'SELECT document_no AS "documentNo", reinsurance_ref AS "reinsuranceRef", voyage_ref AS "voyageRef", deductible_amount AS "deductibleAmount" FROM qnm.emea_reinsurance_document WHERE created_ts = $1 ORDER BY reinsurance_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaReinsuranceDocument[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceDocument>(
      'SELECT document_no AS "documentNo", reinsurance_ref AS "reinsuranceRef", voyage_ref AS "voyageRef", deductible_amount AS "deductibleAmount" FROM qnm.emea_reinsurance_document WHERE deductible_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea reinsurance document enriches when the surveyor report arrives. */
export function isEmeaReinsuranceDocumentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance document reverses when the surveyor report arrives. */
export function isEmeaReinsuranceDocumentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance document extracts for the quarter-end accrual. */
export function isEmeaReinsuranceDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance document screens for the quarter-end accrual. */
export function isEmeaReinsuranceDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance document reverses before it reaches the ledger. */
export function isEmeaReinsuranceDocumentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance document screens before it reaches the ledger. */
export function isEmeaReinsuranceDocumentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

