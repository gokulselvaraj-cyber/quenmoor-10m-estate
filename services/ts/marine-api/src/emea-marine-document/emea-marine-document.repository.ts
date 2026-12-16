// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-document - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaMarineDocument } from './emea-marine-document.model';

export class EmeaMarineDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByDocumentNo(documentNo: string): Promise<EmeaMarineDocument[]> {
    const { rows } = await this.pool.query<EmeaMarineDocument>(
      'SELECT document_no AS "documentNo", marine_ref AS "marineRef", updated_ts AS "updatedTs", lien_flag AS "lienFlag" FROM qnm.emea_marine_document WHERE document_no = $1 ORDER BY marine_ref LIMIT 500',
      [documentNo],
    );
    return rows;
  }

  async findByMarineRef(marineRef: string): Promise<EmeaMarineDocument[]> {
    const { rows } = await this.pool.query<EmeaMarineDocument>(
      'SELECT document_no AS "documentNo", marine_ref AS "marineRef", updated_ts AS "updatedTs", lien_flag AS "lienFlag" FROM qnm.emea_marine_document WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 100',
      [marineRef],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaMarineDocument[]> {
    const { rows } = await this.pool.query<EmeaMarineDocument>(
      'SELECT document_no AS "documentNo", marine_ref AS "marineRef", updated_ts AS "updatedTs", lien_flag AS "lienFlag" FROM qnm.emea_marine_document WHERE approved_flag = $1 ORDER BY marine_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

}

/** Emea marine document loads when the surveyor report arrives. */
export function isEmeaMarineDocumentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine document loads when the surveyor report arrives. */
export function isEmeaMarineDocumentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine document recalculates when the vessel changes flag. */
export function isEmeaMarineDocumentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine document validates for the claims handler queue. */
export function isEmeaMarineDocumentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine document reverses ahead of the audit cut-off. */
export function isEmeaMarineDocumentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine document flags before it reaches the ledger. */
export function isEmeaMarineDocumentWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

