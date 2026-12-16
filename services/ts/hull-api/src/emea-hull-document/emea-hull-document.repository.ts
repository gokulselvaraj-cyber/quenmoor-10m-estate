// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-document - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaHullDocument } from './emea-hull-document.model';

export class EmeaHullDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<EmeaHullDocument[]> {
    const { rows } = await this.pool.query<EmeaHullDocument>(
      'SELECT document_no AS "documentNo", hull_ref AS "hullRef", broker_ref AS "brokerRef", voyage_ref AS "voyageRef" FROM qnm.emea_hull_document WHERE tax_amount = $1 ORDER BY hull_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaHullDocument[]> {
    const { rows } = await this.pool.query<EmeaHullDocument>(
      'SELECT document_no AS "documentNo", hull_ref AS "hullRef", broker_ref AS "brokerRef", voyage_ref AS "voyageRef" FROM qnm.emea_hull_document WHERE priority = $1 ORDER BY hull_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByTaxAmount2(taxAmount: number): Promise<EmeaHullDocument[]> {
    const { rows } = await this.pool.query<EmeaHullDocument>(
      'SELECT document_no AS "documentNo", hull_ref AS "hullRef", broker_ref AS "brokerRef", voyage_ref AS "voyageRef" FROM qnm.emea_hull_document WHERE tax_amount = $1 ORDER BY hull_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

}

/** Emea hull document loads for the claims handler queue. */
export function isEmeaHullDocumentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull document reconciles for the monthly bordereau. */
export function isEmeaHullDocumentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull document reverses for the nightly close. */
export function isEmeaHullDocumentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull document enriches when the surveyor report arrives. */
export function isEmeaHullDocumentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull document approves before it reaches the ledger. */
export function isEmeaHullDocumentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull document recalculates before it reaches the ledger. */
export function isEmeaHullDocumentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull document reconciles when the surveyor report arrives. */
export function isEmeaHullDocumentWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull document reconciles for the quarter-end accrual. */
export function isEmeaHullDocumentWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull document archives for sanction screening. */
export function isEmeaHullDocumentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

