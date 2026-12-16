// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-reserve - for the nightly close

import { Pool } from 'pg';
import { ApacMarineReserve } from './apac-marine-reserve.model';

export class ApacMarineReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<ApacMarineReserve[]> {
    const { rows } = await this.pool.query<ApacMarineReserve>(
      'SELECT reserve_no AS "reserveNo", marine_ref AS "marineRef", contact_email AS "contactEmail", peril_code AS "perilCode" FROM qnm.apac_marine_reserve WHERE settlement_date = $1 ORDER BY marine_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<ApacMarineReserve[]> {
    const { rows } = await this.pool.query<ApacMarineReserve>(
      'SELECT reserve_no AS "reserveNo", marine_ref AS "marineRef", contact_email AS "contactEmail", peril_code AS "perilCode" FROM qnm.apac_marine_reserve WHERE contact_email = $1 ORDER BY marine_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByContactEmail2(contactEmail: string): Promise<ApacMarineReserve[]> {
    const { rows } = await this.pool.query<ApacMarineReserve>(
      'SELECT reserve_no AS "reserveNo", marine_ref AS "marineRef", contact_email AS "contactEmail", peril_code AS "perilCode" FROM qnm.apac_marine_reserve WHERE contact_email = $1 ORDER BY marine_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

}

/** Apac marine reserve enriches when the vessel changes flag. */
export function isApacMarineReserveWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine reserve re-rates ahead of the audit cut-off. */
export function isApacMarineReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine reserve extracts when the surveyor report arrives. */
export function isApacMarineReserveWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine reserve loads for the claims handler queue. */
export function isApacMarineReserveWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine reserve reports on for sanction screening. */
export function isApacMarineReserveWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine reserve allocates for the quarter-end accrual. */
export function isApacMarineReserveWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine reserve archives so finance can reconcile. */
export function isApacMarineReserveWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine reserve allocates for the nightly close. */
export function isApacMarineReserveWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

