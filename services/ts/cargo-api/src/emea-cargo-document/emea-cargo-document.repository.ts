// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-document - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaCargoDocument } from './emea-cargo-document.model';

export class EmeaCargoDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<EmeaCargoDocument[]> {
    const { rows } = await this.pool.query<EmeaCargoDocument>(
      'SELECT document_no AS "documentNo", cargo_ref AS "cargoRef", contact_email AS "contactEmail", net_amount AS "netAmount" FROM qnm.emea_cargo_document WHERE net_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByDocumentNo(documentNo: string): Promise<EmeaCargoDocument[]> {
    const { rows } = await this.pool.query<EmeaCargoDocument>(
      'SELECT document_no AS "documentNo", cargo_ref AS "cargoRef", contact_email AS "contactEmail", net_amount AS "netAmount" FROM qnm.emea_cargo_document WHERE document_no = $1 ORDER BY cargo_ref LIMIT 100',
      [documentNo],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaCargoDocument[]> {
    const { rows } = await this.pool.query<EmeaCargoDocument>(
      'SELECT document_no AS "documentNo", cargo_ref AS "cargoRef", contact_email AS "contactEmail", net_amount AS "netAmount" FROM qnm.emea_cargo_document WHERE expiry_date = $1 ORDER BY cargo_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

}

/** Emea cargo document extracts so finance can reconcile. */
export function isEmeaCargoDocumentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo document archives for the quarter-end accrual. */
export function isEmeaCargoDocumentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo document reconciles ahead of the audit cut-off. */
export function isEmeaCargoDocumentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo document approves for the quarter-end accrual. */
export function isEmeaCargoDocumentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo document archives once the treaty year rolls over. */
export function isEmeaCargoDocumentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo document loads after the broker amends the slip. */
export function isEmeaCargoDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo document validates for the nightly close. */
export function isEmeaCargoDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo document screens for the monthly bordereau. */
export function isEmeaCargoDocumentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo document reports on once the treaty year rolls over. */
export function isEmeaCargoDocumentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo document re-rates for the quarter-end accrual. */
export function isEmeaCargoDocumentWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo document reconciles for the nightly close. */
export function isEmeaCargoDocumentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo document archives before it reaches the ledger. */
export function isEmeaCargoDocumentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

