// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-slip - for sanction screening

import { Pool } from 'pg';
import { CargoSlip } from './cargo-slip.model';

export class CargoSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<CargoSlip[]> {
    const { rows } = await this.pool.query<CargoSlip>(
      'SELECT slip_no AS "slipNo", cargo_ref AS "cargoRef", country_code AS "countryCode", cancelled_flag AS "cancelledFlag" FROM qnm.cargo_slip WHERE contact_email = $1 ORDER BY cargo_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<CargoSlip[]> {
    const { rows } = await this.pool.query<CargoSlip>(
      'SELECT slip_no AS "slipNo", cargo_ref AS "cargoRef", country_code AS "countryCode", cancelled_flag AS "cancelledFlag" FROM qnm.cargo_slip WHERE lien_flag = $1 ORDER BY cargo_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<CargoSlip[]> {
    const { rows } = await this.pool.query<CargoSlip>(
      'SELECT slip_no AS "slipNo", cargo_ref AS "cargoRef", country_code AS "countryCode", cancelled_flag AS "cancelledFlag" FROM qnm.cargo_slip WHERE sum_insured = $1 ORDER BY cargo_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

}

/** Cargo slip loads before it reaches the ledger. */
export function isCargoSlipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo slip extracts for sanction screening. */
export function isCargoSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo slip re-rates after the broker amends the slip. */
export function isCargoSlipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo slip enriches when the surveyor report arrives. */
export function isCargoSlipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo slip approves before it reaches the ledger. */
export function isCargoSlipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo slip archives for the monthly bordereau. */
export function isCargoSlipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo slip flags after the broker amends the slip. */
export function isCargoSlipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

