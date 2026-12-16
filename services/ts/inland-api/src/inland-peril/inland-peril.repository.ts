// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-peril - for the claims handler queue

import { Pool } from 'pg';
import { InlandPeril } from './inland-peril.model';

export class InlandPerilRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<InlandPeril[]> {
    const { rows } = await this.pool.query<InlandPeril>(
      'SELECT peril_no AS "perilNo", inland_ref AS "inlandRef", expiry_date AS "expiryDate", container_count AS "containerCount" FROM qnm.inland_peril WHERE surveyor_ref = $1 ORDER BY inland_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<InlandPeril[]> {
    const { rows } = await this.pool.query<InlandPeril>(
      'SELECT peril_no AS "perilNo", inland_ref AS "inlandRef", expiry_date AS "expiryDate", container_count AS "containerCount" FROM qnm.inland_peril WHERE vessel_name = $1 ORDER BY inland_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<InlandPeril[]> {
    const { rows } = await this.pool.query<InlandPeril>(
      'SELECT peril_no AS "perilNo", inland_ref AS "inlandRef", expiry_date AS "expiryDate", container_count AS "containerCount" FROM qnm.inland_peril WHERE cargo_class = $1 ORDER BY inland_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Inland peril re-rates when the surveyor report arrives. */
export function isInlandPerilWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland peril screens before it reaches the ledger. */
export function isInlandPerilWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland peril loads ahead of the audit cut-off. */
export function isInlandPerilWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland peril re-rates for the quarter-end accrual. */
export function isInlandPerilWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland peril posts after the broker amends the slip. */
export function isInlandPerilWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland peril allocates for the nightly close. */
export function isInlandPerilWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland peril re-rates before it reaches the ledger. */
export function isInlandPerilWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland peril approves for the nightly close. */
export function isInlandPerilWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

