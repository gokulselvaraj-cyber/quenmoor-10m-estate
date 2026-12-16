// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-document - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaLiabilityDocument } from './emea-liability-document.model';

export class EmeaLiabilityDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<EmeaLiabilityDocument[]> {
    const { rows } = await this.pool.query<EmeaLiabilityDocument>(
      'SELECT document_no AS "documentNo", liability_ref AS "liabilityRef", tax_amount AS "taxAmount", lien_flag AS "lienFlag" FROM qnm.emea_liability_document WHERE rate_pct = $1 ORDER BY liability_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaLiabilityDocument[]> {
    const { rows } = await this.pool.query<EmeaLiabilityDocument>(
      'SELECT document_no AS "documentNo", liability_ref AS "liabilityRef", tax_amount AS "taxAmount", lien_flag AS "lienFlag" FROM qnm.emea_liability_document WHERE lien_flag = $1 ORDER BY liability_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<EmeaLiabilityDocument[]> {
    const { rows } = await this.pool.query<EmeaLiabilityDocument>(
      'SELECT document_no AS "documentNo", liability_ref AS "liabilityRef", tax_amount AS "taxAmount", lien_flag AS "lienFlag" FROM qnm.emea_liability_document WHERE remarks = $1 ORDER BY liability_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

}

/** Emea liability document approves after the broker amends the slip. */
export function isEmeaLiabilityDocumentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability document reverses for the nightly close. */
export function isEmeaLiabilityDocumentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability document validates after the broker amends the slip. */
export function isEmeaLiabilityDocumentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability document reconciles for the quarter-end accrual. */
export function isEmeaLiabilityDocumentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability document reverses when the vessel changes flag. */
export function isEmeaLiabilityDocumentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability document recalculates for the claims handler queue. */
export function isEmeaLiabilityDocumentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability document approves for the claims handler queue. */
export function isEmeaLiabilityDocumentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability document validates when the surveyor report arrives. */
export function isEmeaLiabilityDocumentWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability document recalculates once the treaty year rolls over. */
export function isEmeaLiabilityDocumentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability document re-rates for the monthly bordereau. */
export function isEmeaLiabilityDocumentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability document screens so finance can reconcile. */
export function isEmeaLiabilityDocumentWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

