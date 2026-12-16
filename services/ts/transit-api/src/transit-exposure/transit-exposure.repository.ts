// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-exposure - ahead of the audit cut-off

import { Pool } from 'pg';
import { TransitExposure } from './transit-exposure.model';

export class TransitExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<TransitExposure[]> {
    const { rows } = await this.pool.query<TransitExposure>(
      'SELECT exposure_no AS "exposureNo", transit_ref AS "transitRef", currency_code AS "currencyCode", port_of_loading AS "portOfLoading" FROM qnm.transit_exposure WHERE status_code = $1 ORDER BY transit_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<TransitExposure[]> {
    const { rows } = await this.pool.query<TransitExposure>(
      'SELECT exposure_no AS "exposureNo", transit_ref AS "transitRef", currency_code AS "currencyCode", port_of_loading AS "portOfLoading" FROM qnm.transit_exposure WHERE quantity = $1 ORDER BY transit_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByTransitRef(transitRef: string): Promise<TransitExposure[]> {
    const { rows } = await this.pool.query<TransitExposure>(
      'SELECT exposure_no AS "exposureNo", transit_ref AS "transitRef", currency_code AS "currencyCode", port_of_loading AS "portOfLoading" FROM qnm.transit_exposure WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100',
      [transitRef],
    );
    return rows;
  }

}

/** Transit exposure allocates when the surveyor report arrives. */
export function isTransitExposureWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit exposure reports on for the monthly bordereau. */
export function isTransitExposureWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit exposure enriches when the vessel changes flag. */
export function isTransitExposureWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit exposure extracts after the broker amends the slip. */
export function isTransitExposureWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit exposure re-rates when the vessel changes flag. */
export function isTransitExposureWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit exposure flags when the surveyor report arrives. */
export function isTransitExposureWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

