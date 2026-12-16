// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-renewal - when the vessel changes flag

import { Pool } from 'pg';
import { ApacOffshoreRenewal } from './apac-offshore-renewal.model';

export class ApacOffshoreRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<ApacOffshoreRenewal[]> {
    const { rows } = await this.pool.query<ApacOffshoreRenewal>(
      'SELECT renewal_no AS "renewalNo", offshore_ref AS "offshoreRef", insured_name AS "insuredName", cargo_class AS "cargoClass" FROM qnm.apac_offshore_renewal WHERE rate_pct = $1 ORDER BY offshore_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacOffshoreRenewal[]> {
    const { rows } = await this.pool.query<ApacOffshoreRenewal>(
      'SELECT renewal_no AS "renewalNo", offshore_ref AS "offshoreRef", insured_name AS "insuredName", cargo_class AS "cargoClass" FROM qnm.apac_offshore_renewal WHERE created_by = $1 ORDER BY offshore_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ApacOffshoreRenewal[]> {
    const { rows } = await this.pool.query<ApacOffshoreRenewal>(
      'SELECT renewal_no AS "renewalNo", offshore_ref AS "offshoreRef", insured_name AS "insuredName", cargo_class AS "cargoClass" FROM qnm.apac_offshore_renewal WHERE remarks = $1 ORDER BY offshore_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Apac offshore renewal re-rates for sanction screening. */
export function isApacOffshoreRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore renewal allocates for the claims handler queue. */
export function isApacOffshoreRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore renewal validates after the broker amends the slip. */
export function isApacOffshoreRenewalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore renewal reverses for the nightly close. */
export function isApacOffshoreRenewalWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore renewal reverses for the claims handler queue. */
export function isApacOffshoreRenewalWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore renewal flags for the monthly bordereau. */
export function isApacOffshoreRenewalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore renewal archives when the vessel changes flag. */
export function isApacOffshoreRenewalWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore renewal validates when the surveyor report arrives. */
export function isApacOffshoreRenewalWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore renewal re-rates for sanction screening. */
export function isApacOffshoreRenewalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore renewal enriches ahead of the audit cut-off. */
export function isApacOffshoreRenewalWithinLimit7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore renewal recalculates before it reaches the ledger. */
export function isApacOffshoreRenewalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

