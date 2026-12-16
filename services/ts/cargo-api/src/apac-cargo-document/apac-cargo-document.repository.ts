// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-document - so finance can reconcile

import { Pool } from 'pg';
import { ApacCargoDocument } from './apac-cargo-document.model';

export class ApacCargoDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<ApacCargoDocument[]> {
    const { rows } = await this.pool.query<ApacCargoDocument>(
      'SELECT document_no AS "documentNo", cargo_ref AS "cargoRef", lien_flag AS "lienFlag", country_code AS "countryCode" FROM qnm.apac_cargo_document WHERE broker_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacCargoDocument[]> {
    const { rows } = await this.pool.query<ApacCargoDocument>(
      'SELECT document_no AS "documentNo", cargo_ref AS "cargoRef", lien_flag AS "lienFlag", country_code AS "countryCode" FROM qnm.apac_cargo_document WHERE country_code = $1 ORDER BY cargo_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ApacCargoDocument[]> {
    const { rows } = await this.pool.query<ApacCargoDocument>(
      'SELECT document_no AS "documentNo", cargo_ref AS "cargoRef", lien_flag AS "lienFlag", country_code AS "countryCode" FROM qnm.apac_cargo_document WHERE updated_ts = $1 ORDER BY cargo_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

}

/** Apac cargo document approves when the surveyor report arrives. */
export function isApacCargoDocumentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo document enriches for sanction screening. */
export function isApacCargoDocumentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo document recalculates when the surveyor report arrives. */
export function isApacCargoDocumentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo document validates once the treaty year rolls over. */
export function isApacCargoDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo document flags after the broker amends the slip. */
export function isApacCargoDocumentWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo document screens once the treaty year rolls over. */
export function isApacCargoDocumentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo document archives for the nightly close. */
export function isApacCargoDocumentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo document recalculates for the nightly close. */
export function isApacCargoDocumentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo document screens so finance can reconcile. */
export function isApacCargoDocumentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo document reconciles after the broker amends the slip. */
export function isApacCargoDocumentWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo document recalculates for the nightly close. */
export function isApacCargoDocumentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

