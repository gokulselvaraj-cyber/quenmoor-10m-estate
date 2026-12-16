// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-document - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaInlandDocument } from './emea-inland-document.model';

export class EmeaInlandDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByInlandRef(inlandRef: string): Promise<EmeaInlandDocument[]> {
    const { rows } = await this.pool.query<EmeaInlandDocument>(
      'SELECT document_no AS "documentNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", reserve_amount AS "reserveAmount" FROM qnm.emea_inland_document WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 500',
      [inlandRef],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaInlandDocument[]> {
    const { rows } = await this.pool.query<EmeaInlandDocument>(
      'SELECT document_no AS "documentNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", reserve_amount AS "reserveAmount" FROM qnm.emea_inland_document WHERE created_ts = $1 ORDER BY inland_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaInlandDocument[]> {
    const { rows } = await this.pool.query<EmeaInlandDocument>(
      'SELECT document_no AS "documentNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", reserve_amount AS "reserveAmount" FROM qnm.emea_inland_document WHERE port_of_discharge = $1 ORDER BY inland_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea inland document posts before it reaches the ledger. */
export function isEmeaInlandDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland document flags when the vessel changes flag. */
export function isEmeaInlandDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland document recalculates for the nightly close. */
export function isEmeaInlandDocumentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland document enriches so finance can reconcile. */
export function isEmeaInlandDocumentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland document recalculates for the quarter-end accrual. */
export function isEmeaInlandDocumentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland document screens when the vessel changes flag. */
export function isEmeaInlandDocumentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland document re-rates after the broker amends the slip. */
export function isEmeaInlandDocumentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland document extracts when the vessel changes flag. */
export function isEmeaInlandDocumentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland document re-rates when the surveyor report arrives. */
export function isEmeaInlandDocumentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

