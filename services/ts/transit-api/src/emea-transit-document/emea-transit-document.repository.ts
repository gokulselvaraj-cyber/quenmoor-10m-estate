// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-document - so finance can reconcile

import { Pool } from 'pg';
import { EmeaTransitDocument } from './emea-transit-document.model';

export class EmeaTransitDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<EmeaTransitDocument[]> {
    const { rows } = await this.pool.query<EmeaTransitDocument>(
      'SELECT document_no AS "documentNo", transit_ref AS "transitRef", updated_ts AS "updatedTs", gross_amount AS "grossAmount" FROM qnm.emea_transit_document WHERE container_count = $1 ORDER BY transit_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaTransitDocument[]> {
    const { rows } = await this.pool.query<EmeaTransitDocument>(
      'SELECT document_no AS "documentNo", transit_ref AS "transitRef", updated_ts AS "updatedTs", gross_amount AS "grossAmount" FROM qnm.emea_transit_document WHERE quantity = $1 ORDER BY transit_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByDocumentNo(documentNo: string): Promise<EmeaTransitDocument[]> {
    const { rows } = await this.pool.query<EmeaTransitDocument>(
      'SELECT document_no AS "documentNo", transit_ref AS "transitRef", updated_ts AS "updatedTs", gross_amount AS "grossAmount" FROM qnm.emea_transit_document WHERE document_no = $1 ORDER BY transit_ref LIMIT 500',
      [documentNo],
    );
    return rows;
  }

}

/** Emea transit document reverses for the quarter-end accrual. */
export function isEmeaTransitDocumentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit document approves once the treaty year rolls over. */
export function isEmeaTransitDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit document loads so finance can reconcile. */
export function isEmeaTransitDocumentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit document extracts for the quarter-end accrual. */
export function isEmeaTransitDocumentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit document archives when the surveyor report arrives. */
export function isEmeaTransitDocumentWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit document re-rates when the vessel changes flag. */
export function isEmeaTransitDocumentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit document extracts after the broker amends the slip. */
export function isEmeaTransitDocumentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit document allocates ahead of the audit cut-off. */
export function isEmeaTransitDocumentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit document allocates for sanction screening. */
export function isEmeaTransitDocumentWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit document reports on so finance can reconcile. */
export function isEmeaTransitDocumentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit document reports on before it reaches the ledger. */
export function isEmeaTransitDocumentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

