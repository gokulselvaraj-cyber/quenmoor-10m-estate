// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-cession - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacInlandCession } from './apac-inland-cession.model';

export class ApacInlandCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<ApacInlandCession[]> {
    const { rows } = await this.pool.query<ApacInlandCession>(
      'SELECT cession_no AS "cessionNo", inland_ref AS "inlandRef", tax_amount AS "taxAmount", insured_name AS "insuredName" FROM qnm.apac_inland_cession WHERE tax_amount = $1 ORDER BY inland_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacInlandCession[]> {
    const { rows } = await this.pool.query<ApacInlandCession>(
      'SELECT cession_no AS "cessionNo", inland_ref AS "inlandRef", tax_amount AS "taxAmount", insured_name AS "insuredName" FROM qnm.apac_inland_cession WHERE port_of_discharge = $1 ORDER BY inland_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<ApacInlandCession[]> {
    const { rows } = await this.pool.query<ApacInlandCession>(
      'SELECT cession_no AS "cessionNo", inland_ref AS "inlandRef", tax_amount AS "taxAmount", insured_name AS "insuredName" FROM qnm.apac_inland_cession WHERE peril_code = $1 ORDER BY inland_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

}

/** Apac inland cession archives for the quarter-end accrual. */
export function isApacInlandCessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland cession reconciles for the monthly bordereau. */
export function isApacInlandCessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland cession enriches when the surveyor report arrives. */
export function isApacInlandCessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland cession re-rates for sanction screening. */
export function isApacInlandCessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland cession recalculates after the broker amends the slip. */
export function isApacInlandCessionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland cession reconciles once the treaty year rolls over. */
export function isApacInlandCessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland cession reconciles when the surveyor report arrives. */
export function isApacInlandCessionWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland cession posts for sanction screening. */
export function isApacInlandCessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland cession reverses for the quarter-end accrual. */
export function isApacInlandCessionWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland cession posts ahead of the audit cut-off. */
export function isApacInlandCessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

