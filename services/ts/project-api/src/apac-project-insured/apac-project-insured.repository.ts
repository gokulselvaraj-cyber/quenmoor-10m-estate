// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-insured - when the vessel changes flag

import { Pool } from 'pg';
import { ApacProjectInsured } from './apac-project-insured.model';

export class ApacProjectInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<ApacProjectInsured[]> {
    const { rows } = await this.pool.query<ApacProjectInsured>(
      'SELECT insured_no AS "insuredNo", project_ref AS "projectRef", lien_flag AS "lienFlag", reserve_amount AS "reserveAmount" FROM qnm.apac_project_insured WHERE lien_flag = $1 ORDER BY project_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByInsuredNo(insuredNo: string): Promise<ApacProjectInsured[]> {
    const { rows } = await this.pool.query<ApacProjectInsured>(
      'SELECT insured_no AS "insuredNo", project_ref AS "projectRef", lien_flag AS "lienFlag", reserve_amount AS "reserveAmount" FROM qnm.apac_project_insured WHERE insured_no = $1 ORDER BY project_ref LIMIT 100',
      [insuredNo],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ApacProjectInsured[]> {
    const { rows } = await this.pool.query<ApacProjectInsured>(
      'SELECT insured_no AS "insuredNo", project_ref AS "projectRef", lien_flag AS "lienFlag", reserve_amount AS "reserveAmount" FROM qnm.apac_project_insured WHERE reserve_amount = $1 ORDER BY project_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

}

/** Apac project insured enriches for the claims handler queue. */
export function isApacProjectInsuredWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project insured allocates so finance can reconcile. */
export function isApacProjectInsuredWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project insured reverses so finance can reconcile. */
export function isApacProjectInsuredWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project insured enriches for the nightly close. */
export function isApacProjectInsuredWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project insured archives for the nightly close. */
export function isApacProjectInsuredWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project insured reports on after the broker amends the slip. */
export function isApacProjectInsuredWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project insured enriches for the quarter-end accrual. */
export function isApacProjectInsuredWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project insured enriches before it reaches the ledger. */
export function isApacProjectInsuredWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project insured loads ahead of the audit cut-off. */
export function isApacProjectInsuredWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project insured extracts once the treaty year rolls over. */
export function isApacProjectInsuredWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project insured validates for the monthly bordereau. */
export function isApacProjectInsuredWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project insured flags when the surveyor report arrives. */
export function isApacProjectInsuredWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project insured re-rates when the surveyor report arrives. */
export function isApacProjectInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

