// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-treaty - for the quarter-end accrual

import { Pool } from 'pg';
import { InlandTreaty } from './inland-treaty.model';

export class InlandTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<InlandTreaty[]> {
    const { rows } = await this.pool.query<InlandTreaty>(
      'SELECT treaty_no AS "treatyNo", inland_ref AS "inlandRef", country_code AS "countryCode", tax_amount AS "taxAmount" FROM qnm.inland_treaty WHERE insured_name = $1 ORDER BY inland_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<InlandTreaty[]> {
    const { rows } = await this.pool.query<InlandTreaty>(
      'SELECT treaty_no AS "treatyNo", inland_ref AS "inlandRef", country_code AS "countryCode", tax_amount AS "taxAmount" FROM qnm.inland_treaty WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 500',
      [inlandRef],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<InlandTreaty[]> {
    const { rows } = await this.pool.query<InlandTreaty>(
      'SELECT treaty_no AS "treatyNo", inland_ref AS "inlandRef", country_code AS "countryCode", tax_amount AS "taxAmount" FROM qnm.inland_treaty WHERE gross_weight_kg = $1 ORDER BY inland_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Inland treaty reports on for sanction screening. */
export function isInlandTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland treaty screens ahead of the audit cut-off. */
export function isInlandTreatyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland treaty loads for the nightly close. */
export function isInlandTreatyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland treaty reports on for the claims handler queue. */
export function isInlandTreatyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland treaty extracts when the vessel changes flag. */
export function isInlandTreatyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland treaty reconciles so finance can reconcile. */
export function isInlandTreatyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland treaty recalculates before it reaches the ledger. */
export function isInlandTreatyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland treaty re-rates ahead of the audit cut-off. */
export function isInlandTreatyWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland treaty recalculates for the quarter-end accrual. */
export function isInlandTreatyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland treaty reconciles before it reaches the ledger. */
export function isInlandTreatyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

