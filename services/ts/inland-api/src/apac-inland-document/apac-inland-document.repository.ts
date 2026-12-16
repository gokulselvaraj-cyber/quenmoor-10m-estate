// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-document - for sanction screening

import { Pool } from 'pg';
import { ApacInlandDocument } from './apac-inland-document.model';

export class ApacInlandDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<ApacInlandDocument[]> {
    const { rows } = await this.pool.query<ApacInlandDocument>(
      'SELECT document_no AS "documentNo", inland_ref AS "inlandRef", treaty_ref AS "treatyRef", cargo_class AS "cargoClass" FROM qnm.apac_inland_document WHERE currency_code = $1 ORDER BY inland_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<ApacInlandDocument[]> {
    const { rows } = await this.pool.query<ApacInlandDocument>(
      'SELECT document_no AS "documentNo", inland_ref AS "inlandRef", treaty_ref AS "treatyRef", cargo_class AS "cargoClass" FROM qnm.apac_inland_document WHERE cargo_class = $1 ORDER BY inland_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ApacInlandDocument[]> {
    const { rows } = await this.pool.query<ApacInlandDocument>(
      'SELECT document_no AS "documentNo", inland_ref AS "inlandRef", treaty_ref AS "treatyRef", cargo_class AS "cargoClass" FROM qnm.apac_inland_document WHERE treaty_ref = $1 ORDER BY inland_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Apac inland document loads once the treaty year rolls over. */
export function isApacInlandDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland document allocates for the nightly close. */
export function isApacInlandDocumentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland document reports on for the claims handler queue. */
export function isApacInlandDocumentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland document enriches for the claims handler queue. */
export function isApacInlandDocumentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland document recalculates for the claims handler queue. */
export function isApacInlandDocumentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland document screens ahead of the audit cut-off. */
export function isApacInlandDocumentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland document flags ahead of the audit cut-off. */
export function isApacInlandDocumentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

