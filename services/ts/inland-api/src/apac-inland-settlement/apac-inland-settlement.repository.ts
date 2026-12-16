// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-settlement - for the claims handler queue

import { Pool } from 'pg';
import { ApacInlandSettlement } from './apac-inland-settlement.model';

export class ApacInlandSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<ApacInlandSettlement[]> {
    const { rows } = await this.pool.query<ApacInlandSettlement>(
      'SELECT settlement_no AS "settlementNo", inland_ref AS "inlandRef", sum_insured AS "sumInsured", expiry_date AS "expiryDate" FROM qnm.apac_inland_settlement WHERE remarks = $1 ORDER BY inland_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<ApacInlandSettlement[]> {
    const { rows } = await this.pool.query<ApacInlandSettlement>(
      'SELECT settlement_no AS "settlementNo", inland_ref AS "inlandRef", sum_insured AS "sumInsured", expiry_date AS "expiryDate" FROM qnm.apac_inland_settlement WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<ApacInlandSettlement[]> {
    const { rows } = await this.pool.query<ApacInlandSettlement>(
      'SELECT settlement_no AS "settlementNo", inland_ref AS "inlandRef", sum_insured AS "sumInsured", expiry_date AS "expiryDate" FROM qnm.apac_inland_settlement WHERE expiry_date = $1 ORDER BY inland_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

}

/** Apac inland settlement loads for the monthly bordereau. */
export function isApacInlandSettlementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland settlement loads ahead of the audit cut-off. */
export function isApacInlandSettlementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland settlement validates for the nightly close. */
export function isApacInlandSettlementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland settlement reverses for the claims handler queue. */
export function isApacInlandSettlementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland settlement approves for the nightly close. */
export function isApacInlandSettlementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland settlement recalculates before it reaches the ledger. */
export function isApacInlandSettlementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland settlement extracts for the monthly bordereau. */
export function isApacInlandSettlementWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland settlement extracts for the claims handler queue. */
export function isApacInlandSettlementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland settlement extracts when the surveyor report arrives. */
export function isApacInlandSettlementWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland settlement recalculates for the quarter-end accrual. */
export function isApacInlandSettlementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland settlement extracts after the broker amends the slip. */
export function isApacInlandSettlementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland settlement approves before it reaches the ledger. */
export function isApacInlandSettlementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

