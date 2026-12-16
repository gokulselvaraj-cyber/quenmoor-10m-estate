// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-exposure - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacCargoExposure } from './apac-cargo-exposure.model';

export class ApacCargoExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<ApacCargoExposure[]> {
    const { rows } = await this.pool.query<ApacCargoExposure>(
      'SELECT exposure_no AS "exposureNo", cargo_ref AS "cargoRef", deductible_amount AS "deductibleAmount", container_count AS "containerCount" FROM qnm.apac_cargo_exposure WHERE remarks = $1 ORDER BY cargo_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ApacCargoExposure[]> {
    const { rows } = await this.pool.query<ApacCargoExposure>(
      'SELECT exposure_no AS "exposureNo", cargo_ref AS "cargoRef", deductible_amount AS "deductibleAmount", container_count AS "containerCount" FROM qnm.apac_cargo_exposure WHERE net_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ApacCargoExposure[]> {
    const { rows } = await this.pool.query<ApacCargoExposure>(
      'SELECT exposure_no AS "exposureNo", cargo_ref AS "cargoRef", deductible_amount AS "deductibleAmount", container_count AS "containerCount" FROM qnm.apac_cargo_exposure WHERE broker_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Apac cargo exposure extracts after the broker amends the slip. */
export function isApacCargoExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo exposure recalculates for the quarter-end accrual. */
export function isApacCargoExposureWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo exposure screens when the surveyor report arrives. */
export function isApacCargoExposureWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo exposure reconciles once the treaty year rolls over. */
export function isApacCargoExposureWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo exposure validates for the claims handler queue. */
export function isApacCargoExposureWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo exposure approves before it reaches the ledger. */
export function isApacCargoExposureWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo exposure reverses ahead of the audit cut-off. */
export function isApacCargoExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo exposure posts for the quarter-end accrual. */
export function isApacCargoExposureWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

