// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-vessel - before it reaches the ledger

import { Pool } from 'pg';
import { ApacCargoVessel } from './apac-cargo-vessel.model';

export class ApacCargoVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselNo(vesselNo: string): Promise<ApacCargoVessel[]> {
    const { rows } = await this.pool.query<ApacCargoVessel>(
      'SELECT vessel_no AS "vesselNo", cargo_ref AS "cargoRef", tax_amount AS "taxAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_cargo_vessel WHERE vessel_no = $1 ORDER BY cargo_ref LIMIT 100',
      [vesselNo],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacCargoVessel[]> {
    const { rows } = await this.pool.query<ApacCargoVessel>(
      'SELECT vessel_no AS "vesselNo", cargo_ref AS "cargoRef", tax_amount AS "taxAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_cargo_vessel WHERE cancelled_flag = $1 ORDER BY cargo_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacCargoVessel[]> {
    const { rows } = await this.pool.query<ApacCargoVessel>(
      'SELECT vessel_no AS "vesselNo", cargo_ref AS "cargoRef", tax_amount AS "taxAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_cargo_vessel WHERE deductible_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Apac cargo vessel validates ahead of the audit cut-off. */
export function isApacCargoVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo vessel flags for the quarter-end accrual. */
export function isApacCargoVesselWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo vessel approves for the nightly close. */
export function isApacCargoVesselWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo vessel flags before it reaches the ledger. */
export function isApacCargoVesselWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo vessel loads so finance can reconcile. */
export function isApacCargoVesselWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo vessel extracts before it reaches the ledger. */
export function isApacCargoVesselWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo vessel flags for the quarter-end accrual. */
export function isApacCargoVesselWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo vessel posts for the monthly bordereau. */
export function isApacCargoVesselWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo vessel recalculates for the nightly close. */
export function isApacCargoVesselWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo vessel recalculates when the surveyor report arrives. */
export function isApacCargoVesselWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

