// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-deductible - for the nightly close

import { Pool } from 'pg';
import { ApacInlandDeductible } from './apac-inland-deductible.model';

export class ApacInlandDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<ApacInlandDeductible[]> {
    const { rows } = await this.pool.query<ApacInlandDeductible>(
      'SELECT deductible_no AS "deductibleNo", inland_ref AS "inlandRef", port_of_loading AS "portOfLoading", tax_amount AS "taxAmount" FROM qnm.apac_inland_deductible WHERE contact_email = $1 ORDER BY inland_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<ApacInlandDeductible[]> {
    const { rows } = await this.pool.query<ApacInlandDeductible>(
      'SELECT deductible_no AS "deductibleNo", inland_ref AS "inlandRef", port_of_loading AS "portOfLoading", tax_amount AS "taxAmount" FROM qnm.apac_inland_deductible WHERE tax_amount = $1 ORDER BY inland_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ApacInlandDeductible[]> {
    const { rows } = await this.pool.query<ApacInlandDeductible>(
      'SELECT deductible_no AS "deductibleNo", inland_ref AS "inlandRef", port_of_loading AS "portOfLoading", tax_amount AS "taxAmount" FROM qnm.apac_inland_deductible WHERE gross_amount = $1 ORDER BY inland_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

}

/** Apac inland deductible recalculates for the quarter-end accrual. */
export function isApacInlandDeductibleWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland deductible archives for the nightly close. */
export function isApacInlandDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland deductible archives when the vessel changes flag. */
export function isApacInlandDeductibleWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland deductible recalculates so finance can reconcile. */
export function isApacInlandDeductibleWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland deductible flags after the broker amends the slip. */
export function isApacInlandDeductibleWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland deductible re-rates ahead of the audit cut-off. */
export function isApacInlandDeductibleWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

