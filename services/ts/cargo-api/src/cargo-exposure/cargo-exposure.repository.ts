// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-exposure - before it reaches the ledger

import { Pool } from 'pg';
import { CargoExposure } from './cargo-exposure.model';

export class CargoExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<CargoExposure[]> {
    const { rows } = await this.pool.query<CargoExposure>(
      'SELECT exposure_no AS "exposureNo", cargo_ref AS "cargoRef", contact_email AS "contactEmail", peril_code AS "perilCode" FROM qnm.cargo_exposure WHERE peril_code = $1 ORDER BY cargo_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<CargoExposure[]> {
    const { rows } = await this.pool.query<CargoExposure>(
      'SELECT exposure_no AS "exposureNo", cargo_ref AS "cargoRef", contact_email AS "contactEmail", peril_code AS "perilCode" FROM qnm.cargo_exposure WHERE contact_email = $1 ORDER BY cargo_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<CargoExposure[]> {
    const { rows } = await this.pool.query<CargoExposure>(
      'SELECT exposure_no AS "exposureNo", cargo_ref AS "cargoRef", contact_email AS "contactEmail", peril_code AS "perilCode" FROM qnm.cargo_exposure WHERE rate_pct = $1 ORDER BY cargo_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

}

/** Cargo exposure posts for the claims handler queue. */
export function isCargoExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo exposure extracts ahead of the audit cut-off. */
export function isCargoExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo exposure recalculates for sanction screening. */
export function isCargoExposureWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo exposure loads for the claims handler queue. */
export function isCargoExposureWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo exposure reconciles for the nightly close. */
export function isCargoExposureWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo exposure allocates for the quarter-end accrual. */
export function isCargoExposureWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo exposure reports on when the surveyor report arrives. */
export function isCargoExposureWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo exposure archives for the claims handler queue. */
export function isCargoExposureWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo exposure allocates ahead of the audit cut-off. */
export function isCargoExposureWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo exposure reconciles for the nightly close. */
export function isCargoExposureWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo exposure posts once the treaty year rolls over. */
export function isCargoExposureWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

