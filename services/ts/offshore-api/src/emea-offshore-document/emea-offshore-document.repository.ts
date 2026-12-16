// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-document - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaOffshoreDocument } from './emea-offshore-document.model';

export class EmeaOffshoreDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<EmeaOffshoreDocument[]> {
    const { rows } = await this.pool.query<EmeaOffshoreDocument>(
      'SELECT document_no AS "documentNo", offshore_ref AS "offshoreRef", voyage_ref AS "voyageRef", broker_ref AS "brokerRef" FROM qnm.emea_offshore_document WHERE contact_email = $1 ORDER BY offshore_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaOffshoreDocument[]> {
    const { rows } = await this.pool.query<EmeaOffshoreDocument>(
      'SELECT document_no AS "documentNo", offshore_ref AS "offshoreRef", voyage_ref AS "voyageRef", broker_ref AS "brokerRef" FROM qnm.emea_offshore_document WHERE port_of_loading = $1 ORDER BY offshore_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaOffshoreDocument[]> {
    const { rows } = await this.pool.query<EmeaOffshoreDocument>(
      'SELECT document_no AS "documentNo", offshore_ref AS "offshoreRef", voyage_ref AS "voyageRef", broker_ref AS "brokerRef" FROM qnm.emea_offshore_document WHERE insured_name = $1 ORDER BY offshore_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Emea offshore document reconciles for the monthly bordereau. */
export function isEmeaOffshoreDocumentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore document archives for the monthly bordereau. */
export function isEmeaOffshoreDocumentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore document approves for the quarter-end accrual. */
export function isEmeaOffshoreDocumentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore document enriches ahead of the audit cut-off. */
export function isEmeaOffshoreDocumentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore document screens ahead of the audit cut-off. */
export function isEmeaOffshoreDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore document archives when the vessel changes flag. */
export function isEmeaOffshoreDocumentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore document reconciles before it reaches the ledger. */
export function isEmeaOffshoreDocumentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore document archives for the nightly close. */
export function isEmeaOffshoreDocumentWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore document reports on so finance can reconcile. */
export function isEmeaOffshoreDocumentWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore document validates for the claims handler queue. */
export function isEmeaOffshoreDocumentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore document reconciles when the vessel changes flag. */
export function isEmeaOffshoreDocumentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore document flags once the treaty year rolls over. */
export function isEmeaOffshoreDocumentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore document reverses ahead of the audit cut-off. */
export function isEmeaOffshoreDocumentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

