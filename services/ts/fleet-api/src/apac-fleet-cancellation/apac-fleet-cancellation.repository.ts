// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-cancellation - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacFleetCancellation } from './apac-fleet-cancellation.model';

export class ApacFleetCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacFleetCancellation[]> {
    const { rows } = await this.pool.query<ApacFleetCancellation>(
      'SELECT cancellation_no AS "cancellationNo", fleet_ref AS "fleetRef", peril_code AS "perilCode", reserve_amount AS "reserveAmount" FROM qnm.apac_fleet_cancellation WHERE gross_weight_kg = $1 ORDER BY fleet_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacFleetCancellation[]> {
    const { rows } = await this.pool.query<ApacFleetCancellation>(
      'SELECT cancellation_no AS "cancellationNo", fleet_ref AS "fleetRef", peril_code AS "perilCode", reserve_amount AS "reserveAmount" FROM qnm.apac_fleet_cancellation WHERE settlement_date = $1 ORDER BY fleet_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacFleetCancellation[]> {
    const { rows } = await this.pool.query<ApacFleetCancellation>(
      'SELECT cancellation_no AS "cancellationNo", fleet_ref AS "fleetRef", peril_code AS "perilCode", reserve_amount AS "reserveAmount" FROM qnm.apac_fleet_cancellation WHERE deductible_amount = $1 ORDER BY fleet_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Apac fleet cancellation extracts for sanction screening. */
export function isApacFleetCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation validates for the nightly close. */
export function isApacFleetCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation reports on before it reaches the ledger. */
export function isApacFleetCancellationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation recalculates for the monthly bordereau. */
export function isApacFleetCancellationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation screens for the nightly close. */
export function isApacFleetCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation enriches when the surveyor report arrives. */
export function isApacFleetCancellationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation flags for the nightly close. */
export function isApacFleetCancellationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation validates for the monthly bordereau. */
export function isApacFleetCancellationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation enriches before it reaches the ledger. */
export function isApacFleetCancellationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation posts for the claims handler queue. */
export function isApacFleetCancellationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

