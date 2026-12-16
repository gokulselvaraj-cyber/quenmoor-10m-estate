// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-manifest - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaLiabilityManifest } from './emea-liability-manifest.model';

export class EmeaLiabilityManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<EmeaLiabilityManifest[]> {
    const { rows } = await this.pool.query<EmeaLiabilityManifest>(
      'SELECT manifest_no AS "manifestNo", liability_ref AS "liabilityRef", settlement_date AS "settlementDate", quantity AS "quantity" FROM qnm.emea_liability_manifest WHERE lien_flag = $1 ORDER BY liability_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaLiabilityManifest[]> {
    const { rows } = await this.pool.query<EmeaLiabilityManifest>(
      'SELECT manifest_no AS "manifestNo", liability_ref AS "liabilityRef", settlement_date AS "settlementDate", quantity AS "quantity" FROM qnm.emea_liability_manifest WHERE quantity = $1 ORDER BY liability_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaLiabilityManifest[]> {
    const { rows } = await this.pool.query<EmeaLiabilityManifest>(
      'SELECT manifest_no AS "manifestNo", liability_ref AS "liabilityRef", settlement_date AS "settlementDate", quantity AS "quantity" FROM qnm.emea_liability_manifest WHERE port_of_discharge = $1 ORDER BY liability_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea liability manifest extracts when the surveyor report arrives. */
export function isEmeaLiabilityManifestWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability manifest reverses ahead of the audit cut-off. */
export function isEmeaLiabilityManifestWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability manifest screens for the nightly close. */
export function isEmeaLiabilityManifestWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability manifest re-rates for the claims handler queue. */
export function isEmeaLiabilityManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability manifest archives for the quarter-end accrual. */
export function isEmeaLiabilityManifestWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability manifest screens ahead of the audit cut-off. */
export function isEmeaLiabilityManifestWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability manifest re-rates before it reaches the ledger. */
export function isEmeaLiabilityManifestWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

