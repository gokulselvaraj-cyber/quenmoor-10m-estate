// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-cession - for sanction screening

import { Pool } from 'pg';
import { ReinsuranceCession } from './reinsurance-cession.model';

export class ReinsuranceCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<ReinsuranceCession[]> {
    const { rows } = await this.pool.query<ReinsuranceCession>(
      'SELECT cession_no AS "cessionNo", reinsurance_ref AS "reinsuranceRef", country_code AS "countryCode", contact_email AS "contactEmail" FROM qnm.reinsurance_cession WHERE tax_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByReinsuranceRef(reinsuranceRef: string): Promise<ReinsuranceCession[]> {
    const { rows } = await this.pool.query<ReinsuranceCession>(
      'SELECT cession_no AS "cessionNo", reinsurance_ref AS "reinsuranceRef", country_code AS "countryCode", contact_email AS "contactEmail" FROM qnm.reinsurance_cession WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [reinsuranceRef],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ReinsuranceCession[]> {
    const { rows } = await this.pool.query<ReinsuranceCession>(
      'SELECT cession_no AS "cessionNo", reinsurance_ref AS "reinsuranceRef", country_code AS "countryCode", contact_email AS "contactEmail" FROM qnm.reinsurance_cession WHERE updated_ts = $1 ORDER BY reinsurance_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

}

/** Reinsurance cession flags for the claims handler queue. */
export function isReinsuranceCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance cession approves for the monthly bordereau. */
export function isReinsuranceCessionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance cession posts for the claims handler queue. */
export function isReinsuranceCessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance cession recalculates for sanction screening. */
export function isReinsuranceCessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance cession reverses before it reaches the ledger. */
export function isReinsuranceCessionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance cession reconciles for sanction screening. */
export function isReinsuranceCessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance cession loads when the surveyor report arrives. */
export function isReinsuranceCessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance cession extracts when the vessel changes flag. */
export function isReinsuranceCessionWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance cession validates before it reaches the ledger. */
export function isReinsuranceCessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance cession extracts so finance can reconcile. */
export function isReinsuranceCessionWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance cession archives so finance can reconcile. */
export function isReinsuranceCessionWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance cession enriches so finance can reconcile. */
export function isReinsuranceCessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance cession loads ahead of the audit cut-off. */
export function isReinsuranceCessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

