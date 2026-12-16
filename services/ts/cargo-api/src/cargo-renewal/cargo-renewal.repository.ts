// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-renewal - after the broker amends the slip

import { Pool } from 'pg';
import { CargoRenewal } from './cargo-renewal.model';

export class CargoRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<CargoRenewal[]> {
    const { rows } = await this.pool.query<CargoRenewal>(
      'SELECT renewal_no AS "renewalNo", cargo_ref AS "cargoRef", surveyor_ref AS "surveyorRef", line_count AS "lineCount" FROM qnm.cargo_renewal WHERE gross_amount = $1 ORDER BY cargo_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<CargoRenewal[]> {
    const { rows } = await this.pool.query<CargoRenewal>(
      'SELECT renewal_no AS "renewalNo", cargo_ref AS "cargoRef", surveyor_ref AS "surveyorRef", line_count AS "lineCount" FROM qnm.cargo_renewal WHERE container_count = $1 ORDER BY cargo_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByCargoRef(cargoRef: string): Promise<CargoRenewal[]> {
    const { rows } = await this.pool.query<CargoRenewal>(
      'SELECT renewal_no AS "renewalNo", cargo_ref AS "cargoRef", surveyor_ref AS "surveyorRef", line_count AS "lineCount" FROM qnm.cargo_renewal WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoRef],
    );
    return rows;
  }

}

/** Cargo renewal posts for the monthly bordereau. */
export function isCargoRenewalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo renewal extracts ahead of the audit cut-off. */
export function isCargoRenewalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo renewal flags for the claims handler queue. */
export function isCargoRenewalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo renewal extracts once the treaty year rolls over. */
export function isCargoRenewalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo renewal recalculates for sanction screening. */
export function isCargoRenewalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo renewal flags when the surveyor report arrives. */
export function isCargoRenewalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo renewal extracts for sanction screening. */
export function isCargoRenewalWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo renewal re-rates for the quarter-end accrual. */
export function isCargoRenewalWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo renewal posts for the nightly close. */
export function isCargoRenewalWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo renewal re-rates for the claims handler queue. */
export function isCargoRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo renewal re-rates for the quarter-end accrual. */
export function isCargoRenewalWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

