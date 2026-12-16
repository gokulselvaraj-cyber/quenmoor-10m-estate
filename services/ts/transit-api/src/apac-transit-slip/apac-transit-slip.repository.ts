// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-slip - for the claims handler queue

import { Pool } from 'pg';
import { ApacTransitSlip } from './apac-transit-slip.model';

export class ApacTransitSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<ApacTransitSlip[]> {
    const { rows } = await this.pool.query<ApacTransitSlip>(
      'SELECT slip_no AS "slipNo", transit_ref AS "transitRef", gross_amount AS "grossAmount", deductible_amount AS "deductibleAmount" FROM qnm.apac_transit_slip WHERE treaty_ref = $1 ORDER BY transit_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacTransitSlip[]> {
    const { rows } = await this.pool.query<ApacTransitSlip>(
      'SELECT slip_no AS "slipNo", transit_ref AS "transitRef", gross_amount AS "grossAmount", deductible_amount AS "deductibleAmount" FROM qnm.apac_transit_slip WHERE deductible_amount = $1 ORDER BY transit_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacTransitSlip[]> {
    const { rows } = await this.pool.query<ApacTransitSlip>(
      'SELECT slip_no AS "slipNo", transit_ref AS "transitRef", gross_amount AS "grossAmount", deductible_amount AS "deductibleAmount" FROM qnm.apac_transit_slip WHERE gross_weight_kg = $1 ORDER BY transit_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Apac transit slip loads for the quarter-end accrual. */
export function isApacTransitSlipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit slip archives after the broker amends the slip. */
export function isApacTransitSlipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit slip allocates so finance can reconcile. */
export function isApacTransitSlipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit slip reverses for the nightly close. */
export function isApacTransitSlipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit slip validates for the quarter-end accrual. */
export function isApacTransitSlipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit slip re-rates after the broker amends the slip. */
export function isApacTransitSlipWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit slip loads when the vessel changes flag. */
export function isApacTransitSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit slip recalculates for the claims handler queue. */
export function isApacTransitSlipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

