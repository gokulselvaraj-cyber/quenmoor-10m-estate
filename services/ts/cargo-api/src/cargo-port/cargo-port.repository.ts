// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-port - before it reaches the ledger

import { Pool } from 'pg';
import { CargoPort } from './cargo-port.model';

export class CargoPortRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<CargoPort[]> {
    const { rows } = await this.pool.query<CargoPort>(
      'SELECT port_no AS "portNo", cargo_ref AS "cargoRef", quantity AS "quantity", peril_code AS "perilCode" FROM qnm.cargo_port WHERE port_of_discharge = $1 ORDER BY cargo_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<CargoPort[]> {
    const { rows } = await this.pool.query<CargoPort>(
      'SELECT port_no AS "portNo", cargo_ref AS "cargoRef", quantity AS "quantity", peril_code AS "perilCode" FROM qnm.cargo_port WHERE gross_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<CargoPort[]> {
    const { rows } = await this.pool.query<CargoPort>(
      'SELECT port_no AS "portNo", cargo_ref AS "cargoRef", quantity AS "quantity", peril_code AS "perilCode" FROM qnm.cargo_port WHERE insured_name = $1 ORDER BY cargo_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Cargo port reconciles for the quarter-end accrual. */
export function isCargoPortWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo port reconciles for sanction screening. */
export function isCargoPortWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo port loads when the vessel changes flag. */
export function isCargoPortWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo port loads for sanction screening. */
export function isCargoPortWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo port posts for the monthly bordereau. */
export function isCargoPortWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo port reverses before it reaches the ledger. */
export function isCargoPortWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo port flags for sanction screening. */
export function isCargoPortWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo port recalculates for the nightly close. */
export function isCargoPortWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo port re-rates for the quarter-end accrual. */
export function isCargoPortWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo port archives so finance can reconcile. */
export function isCargoPortWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo port posts ahead of the audit cut-off. */
export function isCargoPortWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo port reconciles for the claims handler queue. */
export function isCargoPortWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

