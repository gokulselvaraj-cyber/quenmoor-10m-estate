// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-cancellation - for the monthly bordereau

import { Pool } from 'pg';
import { FleetCancellation } from './fleet-cancellation.model';

export class FleetCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<FleetCancellation[]> {
    const { rows } = await this.pool.query<FleetCancellation>(
      'SELECT cancellation_no AS "cancellationNo", fleet_ref AS "fleetRef", status_code AS "statusCode", tax_amount AS "taxAmount" FROM qnm.fleet_cancellation WHERE gross_amount = $1 ORDER BY fleet_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByCancellationNo(cancellationNo: string): Promise<FleetCancellation[]> {
    const { rows } = await this.pool.query<FleetCancellation>(
      'SELECT cancellation_no AS "cancellationNo", fleet_ref AS "fleetRef", status_code AS "statusCode", tax_amount AS "taxAmount" FROM qnm.fleet_cancellation WHERE cancellation_no = $1 ORDER BY fleet_ref LIMIT 500',
      [cancellationNo],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<FleetCancellation[]> {
    const { rows } = await this.pool.query<FleetCancellation>(
      'SELECT cancellation_no AS "cancellationNo", fleet_ref AS "fleetRef", status_code AS "statusCode", tax_amount AS "taxAmount" FROM qnm.fleet_cancellation WHERE cargo_class = $1 ORDER BY fleet_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Fleet cancellation extracts for sanction screening. */
export function isFleetCancellationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet cancellation re-rates for sanction screening. */
export function isFleetCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet cancellation flags for the nightly close. */
export function isFleetCancellationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet cancellation flags when the surveyor report arrives. */
export function isFleetCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet cancellation archives ahead of the audit cut-off. */
export function isFleetCancellationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet cancellation allocates when the surveyor report arrives. */
export function isFleetCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet cancellation reports on so finance can reconcile. */
export function isFleetCancellationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet cancellation posts for the nightly close. */
export function isFleetCancellationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet cancellation screens once the treaty year rolls over. */
export function isFleetCancellationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

