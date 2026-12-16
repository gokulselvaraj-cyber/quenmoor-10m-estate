// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-document - for sanction screening

import { Pool } from 'pg';
import { ApacTransitDocument } from './apac-transit-document.model';

export class ApacTransitDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByDocumentNo(documentNo: string): Promise<ApacTransitDocument[]> {
    const { rows } = await this.pool.query<ApacTransitDocument>(
      'SELECT document_no AS "documentNo", transit_ref AS "transitRef", expiry_date AS "expiryDate", lien_flag AS "lienFlag" FROM qnm.apac_transit_document WHERE document_no = $1 ORDER BY transit_ref LIMIT 100',
      [documentNo],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<ApacTransitDocument[]> {
    const { rows } = await this.pool.query<ApacTransitDocument>(
      'SELECT document_no AS "documentNo", transit_ref AS "transitRef", expiry_date AS "expiryDate", lien_flag AS "lienFlag" FROM qnm.apac_transit_document WHERE lien_flag = $1 ORDER BY transit_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByTransitRef(transitRef: string): Promise<ApacTransitDocument[]> {
    const { rows } = await this.pool.query<ApacTransitDocument>(
      'SELECT document_no AS "documentNo", transit_ref AS "transitRef", expiry_date AS "expiryDate", lien_flag AS "lienFlag" FROM qnm.apac_transit_document WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100',
      [transitRef],
    );
    return rows;
  }

}

/** Apac transit document approves once the treaty year rolls over. */
export function isApacTransitDocumentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit document flags so finance can reconcile. */
export function isApacTransitDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit document screens for sanction screening. */
export function isApacTransitDocumentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit document allocates before it reaches the ledger. */
export function isApacTransitDocumentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit document reverses when the vessel changes flag. */
export function isApacTransitDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit document flags for sanction screening. */
export function isApacTransitDocumentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit document validates so finance can reconcile. */
export function isApacTransitDocumentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

