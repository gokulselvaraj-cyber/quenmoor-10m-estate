// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-currency - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaFleetCurrency } from './emea-fleet-currency.model';

export class EmeaFleetCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByFleetRef(fleetRef: string): Promise<EmeaFleetCurrency[]> {
    const { rows } = await this.pool.query<EmeaFleetCurrency>(
      'SELECT currency_no AS "currencyNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", reserve_amount AS "reserveAmount" FROM qnm.emea_fleet_currency WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [fleetRef],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaFleetCurrency[]> {
    const { rows } = await this.pool.query<EmeaFleetCurrency>(
      'SELECT currency_no AS "currencyNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", reserve_amount AS "reserveAmount" FROM qnm.emea_fleet_currency WHERE voyage_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaFleetCurrency[]> {
    const { rows } = await this.pool.query<EmeaFleetCurrency>(
      'SELECT currency_no AS "currencyNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", reserve_amount AS "reserveAmount" FROM qnm.emea_fleet_currency WHERE status_code = $1 ORDER BY fleet_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

}

/** Emea fleet currency reverses for the claims handler queue. */
export function isEmeaFleetCurrencyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet currency archives once the treaty year rolls over. */
export function isEmeaFleetCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet currency recalculates when the surveyor report arrives. */
export function isEmeaFleetCurrencyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet currency enriches for the nightly close. */
export function isEmeaFleetCurrencyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet currency recalculates for the nightly close. */
export function isEmeaFleetCurrencyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet currency reverses for the monthly bordereau. */
export function isEmeaFleetCurrencyWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet currency reconciles for the claims handler queue. */
export function isEmeaFleetCurrencyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet currency reconciles when the vessel changes flag. */
export function isEmeaFleetCurrencyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet currency reconciles when the surveyor report arrives. */
export function isEmeaFleetCurrencyWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet currency recalculates after the broker amends the slip. */
export function isEmeaFleetCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet currency reverses ahead of the audit cut-off. */
export function isEmeaFleetCurrencyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet currency reports on when the surveyor report arrives. */
export function isEmeaFleetCurrencyWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet currency recalculates for the monthly bordereau. */
export function isEmeaFleetCurrencyWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

