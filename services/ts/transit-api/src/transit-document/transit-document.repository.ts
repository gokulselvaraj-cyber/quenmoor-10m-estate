// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-document - when the surveyor report arrives

import { Pool } from 'pg';
import { TransitDocument } from './transit-document.model';

export class TransitDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByDocumentNo(documentNo: string): Promise<TransitDocument[]> {
    const { rows } = await this.pool.query<TransitDocument>(
      'SELECT document_no AS "documentNo", transit_ref AS "transitRef", approved_flag AS "approvedFlag", peril_code AS "perilCode" FROM qnm.transit_document WHERE document_no = $1 ORDER BY transit_ref LIMIT 500',
      [documentNo],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<TransitDocument[]> {
    const { rows } = await this.pool.query<TransitDocument>(
      'SELECT document_no AS "documentNo", transit_ref AS "transitRef", approved_flag AS "approvedFlag", peril_code AS "perilCode" FROM qnm.transit_document WHERE vessel_name = $1 ORDER BY transit_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<TransitDocument[]> {
    const { rows } = await this.pool.query<TransitDocument>(
      'SELECT document_no AS "documentNo", transit_ref AS "transitRef", approved_flag AS "approvedFlag", peril_code AS "perilCode" FROM qnm.transit_document WHERE tax_amount = $1 ORDER BY transit_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

}

/** Transit document archives after the broker amends the slip. */
export function isTransitDocumentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit document reconciles for the monthly bordereau. */
export function isTransitDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit document flags once the treaty year rolls over. */
export function isTransitDocumentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit document reports on for sanction screening. */
export function isTransitDocumentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit document reports on for the nightly close. */
export function isTransitDocumentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit document archives so finance can reconcile. */
export function isTransitDocumentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit document allocates for the claims handler queue. */
export function isTransitDocumentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit document extracts after the broker amends the slip. */
export function isTransitDocumentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit document posts ahead of the audit cut-off. */
export function isTransitDocumentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

