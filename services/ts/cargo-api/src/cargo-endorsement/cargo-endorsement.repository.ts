// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-endorsement - after the broker amends the slip

import { Pool } from 'pg';
import { CargoEndorsement } from './cargo-endorsement.model';

export class CargoEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<CargoEndorsement[]> {
    const { rows } = await this.pool.query<CargoEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", net_amount AS "netAmount" FROM qnm.cargo_endorsement WHERE updated_ts = $1 ORDER BY cargo_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<CargoEndorsement[]> {
    const { rows } = await this.pool.query<CargoEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", net_amount AS "netAmount" FROM qnm.cargo_endorsement WHERE created_by = $1 ORDER BY cargo_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<CargoEndorsement[]> {
    const { rows } = await this.pool.query<CargoEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", net_amount AS "netAmount" FROM qnm.cargo_endorsement WHERE vessel_name = $1 ORDER BY cargo_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

}

/** Cargo endorsement recalculates for the quarter-end accrual. */
export function isCargoEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo endorsement reconciles when the surveyor report arrives. */
export function isCargoEndorsementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo endorsement enriches for the nightly close. */
export function isCargoEndorsementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo endorsement flags before it reaches the ledger. */
export function isCargoEndorsementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

