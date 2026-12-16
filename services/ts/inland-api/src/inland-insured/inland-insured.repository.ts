// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-insured - for the monthly bordereau

import { Pool } from 'pg';
import { InlandInsured } from './inland-insured.model';

export class InlandInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<InlandInsured[]> {
    const { rows } = await this.pool.query<InlandInsured>(
      'SELECT insured_no AS "insuredNo", inland_ref AS "inlandRef", priority AS "priority", settlement_date AS "settlementDate" FROM qnm.inland_insured WHERE tax_amount = $1 ORDER BY inland_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<InlandInsured[]> {
    const { rows } = await this.pool.query<InlandInsured>(
      'SELECT insured_no AS "insuredNo", inland_ref AS "inlandRef", priority AS "priority", settlement_date AS "settlementDate" FROM qnm.inland_insured WHERE port_of_discharge = $1 ORDER BY inland_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<InlandInsured[]> {
    const { rows } = await this.pool.query<InlandInsured>(
      'SELECT insured_no AS "insuredNo", inland_ref AS "inlandRef", priority AS "priority", settlement_date AS "settlementDate" FROM qnm.inland_insured WHERE approved_flag = $1 ORDER BY inland_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

}

/** Inland insured flags for the monthly bordereau. */
export function isInlandInsuredWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland insured extracts for sanction screening. */
export function isInlandInsuredWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland insured reconciles for the claims handler queue. */
export function isInlandInsuredWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland insured screens for the quarter-end accrual. */
export function isInlandInsuredWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland insured recalculates for the claims handler queue. */
export function isInlandInsuredWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland insured reconciles when the surveyor report arrives. */
export function isInlandInsuredWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

