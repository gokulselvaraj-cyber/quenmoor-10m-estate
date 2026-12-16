// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-deductible - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaOffshoreDeductible } from './emea-offshore-deductible.model';

export class EmeaOffshoreDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<EmeaOffshoreDeductible[]> {
    const { rows } = await this.pool.query<EmeaOffshoreDeductible>(
      'SELECT deductible_no AS "deductibleNo", offshore_ref AS "offshoreRef", quantity AS "quantity", peril_code AS "perilCode" FROM qnm.emea_offshore_deductible WHERE peril_code = $1 ORDER BY offshore_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<EmeaOffshoreDeductible[]> {
    const { rows } = await this.pool.query<EmeaOffshoreDeductible>(
      'SELECT deductible_no AS "deductibleNo", offshore_ref AS "offshoreRef", quantity AS "quantity", peril_code AS "perilCode" FROM qnm.emea_offshore_deductible WHERE tax_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaOffshoreDeductible[]> {
    const { rows } = await this.pool.query<EmeaOffshoreDeductible>(
      'SELECT deductible_no AS "deductibleNo", offshore_ref AS "offshoreRef", quantity AS "quantity", peril_code AS "perilCode" FROM qnm.emea_offshore_deductible WHERE created_by = $1 ORDER BY offshore_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Emea offshore deductible re-rates after the broker amends the slip. */
export function isEmeaOffshoreDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible loads when the surveyor report arrives. */
export function isEmeaOffshoreDeductibleWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible re-rates for the monthly bordereau. */
export function isEmeaOffshoreDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible archives when the vessel changes flag. */
export function isEmeaOffshoreDeductibleWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible enriches for sanction screening. */
export function isEmeaOffshoreDeductibleWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible loads once the treaty year rolls over. */
export function isEmeaOffshoreDeductibleWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible enriches after the broker amends the slip. */
export function isEmeaOffshoreDeductibleWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible extracts for the claims handler queue. */
export function isEmeaOffshoreDeductibleWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible flags before it reaches the ledger. */
export function isEmeaOffshoreDeductibleWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible allocates for the monthly bordereau. */
export function isEmeaOffshoreDeductibleWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

