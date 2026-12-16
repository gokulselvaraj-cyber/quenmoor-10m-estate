// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-exposure - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaCargoExposure } from './emea-cargo-exposure.model';

export class EmeaCargoExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByExposureNo(exposureNo: string): Promise<EmeaCargoExposure[]> {
    const { rows } = await this.pool.query<EmeaCargoExposure>(
      'SELECT exposure_no AS "exposureNo", cargo_ref AS "cargoRef", port_of_loading AS "portOfLoading", updated_ts AS "updatedTs" FROM qnm.emea_cargo_exposure WHERE exposure_no = $1 ORDER BY cargo_ref LIMIT 100',
      [exposureNo],
    );
    return rows;
  }

  async findByCargoRef(cargoRef: string): Promise<EmeaCargoExposure[]> {
    const { rows } = await this.pool.query<EmeaCargoExposure>(
      'SELECT exposure_no AS "exposureNo", cargo_ref AS "cargoRef", port_of_loading AS "portOfLoading", updated_ts AS "updatedTs" FROM qnm.emea_cargo_exposure WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoRef],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<EmeaCargoExposure[]> {
    const { rows } = await this.pool.query<EmeaCargoExposure>(
      'SELECT exposure_no AS "exposureNo", cargo_ref AS "cargoRef", port_of_loading AS "portOfLoading", updated_ts AS "updatedTs" FROM qnm.emea_cargo_exposure WHERE settlement_date = $1 ORDER BY cargo_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

}

/** Emea cargo exposure loads for the quarter-end accrual. */
export function isEmeaCargoExposureWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo exposure loads once the treaty year rolls over. */
export function isEmeaCargoExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo exposure approves so finance can reconcile. */
export function isEmeaCargoExposureWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo exposure archives so finance can reconcile. */
export function isEmeaCargoExposureWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo exposure validates when the surveyor report arrives. */
export function isEmeaCargoExposureWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo exposure screens once the treaty year rolls over. */
export function isEmeaCargoExposureWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo exposure flags ahead of the audit cut-off. */
export function isEmeaCargoExposureWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo exposure flags once the treaty year rolls over. */
export function isEmeaCargoExposureWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo exposure flags for the monthly bordereau. */
export function isEmeaCargoExposureWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo exposure reverses ahead of the audit cut-off. */
export function isEmeaCargoExposureWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

