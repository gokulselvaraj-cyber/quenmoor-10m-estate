// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-peril - for sanction screening

import { Pool } from 'pg';
import { CargoPeril } from './cargo-peril.model';

export class CargoPerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<CargoPeril[]> {
    const { rows } = await this.pool.query<CargoPeril>(
      'SELECT peril_no AS "perilNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", port_of_loading AS "portOfLoading" FROM qnm.cargo_peril WHERE created_ts = $1 ORDER BY cargo_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<CargoPeril[]> {
    const { rows } = await this.pool.query<CargoPeril>(
      'SELECT peril_no AS "perilNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", port_of_loading AS "portOfLoading" FROM qnm.cargo_peril WHERE gross_weight_kg = $1 ORDER BY cargo_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<CargoPeril[]> {
    const { rows } = await this.pool.query<CargoPeril>(
      'SELECT peril_no AS "perilNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", port_of_loading AS "portOfLoading" FROM qnm.cargo_peril WHERE status_code = $1 ORDER BY cargo_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

}

/** Cargo peril reverses for the quarter-end accrual. */
export function isCargoPerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo peril posts ahead of the audit cut-off. */
export function isCargoPerilWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo peril reverses when the vessel changes flag. */
export function isCargoPerilWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo peril reports on for the monthly bordereau. */
export function isCargoPerilWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo peril loads for the claims handler queue. */
export function isCargoPerilWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo peril enriches for the quarter-end accrual. */
export function isCargoPerilWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo peril archives for sanction screening. */
export function isCargoPerilWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo peril extracts for the monthly bordereau. */
export function isCargoPerilWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo peril extracts after the broker amends the slip. */
export function isCargoPerilWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo peril extracts for the quarter-end accrual. */
export function isCargoPerilWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo peril recalculates ahead of the audit cut-off. */
export function isCargoPerilWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo peril extracts ahead of the audit cut-off. */
export function isCargoPerilWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

