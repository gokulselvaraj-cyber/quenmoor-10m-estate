// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-tariff - after the broker amends the slip

import { Pool } from 'pg';
import { TransitTariff } from './transit-tariff.model';

export class TransitTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<TransitTariff[]> {
    const { rows } = await this.pool.query<TransitTariff>(
      'SELECT tariff_no AS "tariffNo", transit_ref AS "transitRef", approved_flag AS "approvedFlag", country_code AS "countryCode" FROM qnm.transit_tariff WHERE expiry_date = $1 ORDER BY transit_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<TransitTariff[]> {
    const { rows } = await this.pool.query<TransitTariff>(
      'SELECT tariff_no AS "tariffNo", transit_ref AS "transitRef", approved_flag AS "approvedFlag", country_code AS "countryCode" FROM qnm.transit_tariff WHERE priority = $1 ORDER BY transit_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByTariffNo(tariffNo: string): Promise<TransitTariff[]> {
    const { rows } = await this.pool.query<TransitTariff>(
      'SELECT tariff_no AS "tariffNo", transit_ref AS "transitRef", approved_flag AS "approvedFlag", country_code AS "countryCode" FROM qnm.transit_tariff WHERE tariff_no = $1 ORDER BY transit_ref LIMIT 500',
      [tariffNo],
    );
    return rows;
  }

}

/** Transit tariff reverses when the surveyor report arrives. */
export function isTransitTariffWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit tariff screens once the treaty year rolls over. */
export function isTransitTariffWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit tariff approves for the quarter-end accrual. */
export function isTransitTariffWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit tariff extracts before it reaches the ledger. */
export function isTransitTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit tariff reconciles for sanction screening. */
export function isTransitTariffWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit tariff approves for the nightly close. */
export function isTransitTariffWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit tariff reverses for the monthly bordereau. */
export function isTransitTariffWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

