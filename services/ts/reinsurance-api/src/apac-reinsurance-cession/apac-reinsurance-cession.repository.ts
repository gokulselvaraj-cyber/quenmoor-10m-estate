// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-cession - so finance can reconcile

import { Pool } from 'pg';
import { ApacReinsuranceCession } from './apac-reinsurance-cession.model';

export class ApacReinsuranceCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<ApacReinsuranceCession[]> {
    const { rows } = await this.pool.query<ApacReinsuranceCession>(
      'SELECT cession_no AS "cessionNo", reinsurance_ref AS "reinsuranceRef", status_code AS "statusCode", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_reinsurance_cession WHERE approved_flag = $1 ORDER BY reinsurance_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByApprovedFlag2(approvedFlag: boolean): Promise<ApacReinsuranceCession[]> {
    const { rows } = await this.pool.query<ApacReinsuranceCession>(
      'SELECT cession_no AS "cessionNo", reinsurance_ref AS "reinsuranceRef", status_code AS "statusCode", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_reinsurance_cession WHERE approved_flag = $1 ORDER BY reinsurance_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByCessionNo(cessionNo: string): Promise<ApacReinsuranceCession[]> {
    const { rows } = await this.pool.query<ApacReinsuranceCession>(
      'SELECT cession_no AS "cessionNo", reinsurance_ref AS "reinsuranceRef", status_code AS "statusCode", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_reinsurance_cession WHERE cession_no = $1 ORDER BY reinsurance_ref LIMIT 500',
      [cessionNo],
    );
    return rows;
  }

}

/** Apac reinsurance cession reports on ahead of the audit cut-off. */
export function isApacReinsuranceCessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cession screens after the broker amends the slip. */
export function isApacReinsuranceCessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cession re-rates for the claims handler queue. */
export function isApacReinsuranceCessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cession re-rates so finance can reconcile. */
export function isApacReinsuranceCessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cession reverses for the monthly bordereau. */
export function isApacReinsuranceCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cession reconciles when the surveyor report arrives. */
export function isApacReinsuranceCessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cession flags before it reaches the ledger. */
export function isApacReinsuranceCessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cession approves when the surveyor report arrives. */
export function isApacReinsuranceCessionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cession enriches when the surveyor report arrives. */
export function isApacReinsuranceCessionWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cession validates when the surveyor report arrives. */
export function isApacReinsuranceCessionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

