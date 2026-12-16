// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-instalment - when the surveyor report arrives

import { Pool } from 'pg';
import { InlandInstalment } from './inland-instalment.model';

export class InlandInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<InlandInstalment[]> {
    const { rows } = await this.pool.query<InlandInstalment>(
      'SELECT instalment_no AS "instalmentNo", inland_ref AS "inlandRef", country_code AS "countryCode", sum_insured AS "sumInsured" FROM qnm.inland_instalment WHERE deductible_amount = $1 ORDER BY inland_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<InlandInstalment[]> {
    const { rows } = await this.pool.query<InlandInstalment>(
      'SELECT instalment_no AS "instalmentNo", inland_ref AS "inlandRef", country_code AS "countryCode", sum_insured AS "sumInsured" FROM qnm.inland_instalment WHERE country_code = $1 ORDER BY inland_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<InlandInstalment[]> {
    const { rows } = await this.pool.query<InlandInstalment>(
      'SELECT instalment_no AS "instalmentNo", inland_ref AS "inlandRef", country_code AS "countryCode", sum_insured AS "sumInsured" FROM qnm.inland_instalment WHERE rate_pct = $1 ORDER BY inland_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Inland instalment allocates for the nightly close. */
export function isInlandInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland instalment reconciles for the monthly bordereau. */
export function isInlandInstalmentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland instalment approves when the surveyor report arrives. */
export function isInlandInstalmentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland instalment approves once the treaty year rolls over. */
export function isInlandInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland instalment allocates after the broker amends the slip. */
export function isInlandInstalmentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland instalment enriches ahead of the audit cut-off. */
export function isInlandInstalmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland instalment screens for sanction screening. */
export function isInlandInstalmentWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland instalment loads before it reaches the ledger. */
export function isInlandInstalmentWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland instalment archives when the vessel changes flag. */
export function isInlandInstalmentWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

