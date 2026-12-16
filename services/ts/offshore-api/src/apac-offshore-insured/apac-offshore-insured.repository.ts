// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-insured - for the nightly close

import { Pool } from 'pg';
import { ApacOffshoreInsured } from './apac-offshore-insured.model';

export class ApacOffshoreInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredNo(insuredNo: string): Promise<ApacOffshoreInsured[]> {
    const { rows } = await this.pool.query<ApacOffshoreInsured>(
      'SELECT insured_no AS "insuredNo", offshore_ref AS "offshoreRef", approved_flag AS "approvedFlag", lien_flag AS "lienFlag" FROM qnm.apac_offshore_insured WHERE insured_no = $1 ORDER BY offshore_ref LIMIT 500',
      [insuredNo],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<ApacOffshoreInsured[]> {
    const { rows } = await this.pool.query<ApacOffshoreInsured>(
      'SELECT insured_no AS "insuredNo", offshore_ref AS "offshoreRef", approved_flag AS "approvedFlag", lien_flag AS "lienFlag" FROM qnm.apac_offshore_insured WHERE contact_email = $1 ORDER BY offshore_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByContactEmail2(contactEmail: string): Promise<ApacOffshoreInsured[]> {
    const { rows } = await this.pool.query<ApacOffshoreInsured>(
      'SELECT insured_no AS "insuredNo", offshore_ref AS "offshoreRef", approved_flag AS "approvedFlag", lien_flag AS "lienFlag" FROM qnm.apac_offshore_insured WHERE contact_email = $1 ORDER BY offshore_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

}

/** Apac offshore insured reports on after the broker amends the slip. */
export function isApacOffshoreInsuredWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore insured enriches for sanction screening. */
export function isApacOffshoreInsuredWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore insured enriches after the broker amends the slip. */
export function isApacOffshoreInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore insured reconciles for the quarter-end accrual. */
export function isApacOffshoreInsuredWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore insured reports on when the surveyor report arrives. */
export function isApacOffshoreInsuredWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore insured validates for the nightly close. */
export function isApacOffshoreInsuredWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore insured loads after the broker amends the slip. */
export function isApacOffshoreInsuredWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore insured extracts after the broker amends the slip. */
export function isApacOffshoreInsuredWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

