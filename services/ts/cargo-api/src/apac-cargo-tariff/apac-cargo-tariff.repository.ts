// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-tariff - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacCargoTariff } from './apac-cargo-tariff.model';

export class ApacCargoTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<ApacCargoTariff[]> {
    const { rows } = await this.pool.query<ApacCargoTariff>(
      'SELECT tariff_no AS "tariffNo", cargo_ref AS "cargoRef", deductible_amount AS "deductibleAmount", peril_code AS "perilCode" FROM qnm.apac_cargo_tariff WHERE voyage_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ApacCargoTariff[]> {
    const { rows } = await this.pool.query<ApacCargoTariff>(
      'SELECT tariff_no AS "tariffNo", cargo_ref AS "cargoRef", deductible_amount AS "deductibleAmount", peril_code AS "perilCode" FROM qnm.apac_cargo_tariff WHERE net_amount = $1 ORDER BY cargo_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByCargoRef(cargoRef: string): Promise<ApacCargoTariff[]> {
    const { rows } = await this.pool.query<ApacCargoTariff>(
      'SELECT tariff_no AS "tariffNo", cargo_ref AS "cargoRef", deductible_amount AS "deductibleAmount", peril_code AS "perilCode" FROM qnm.apac_cargo_tariff WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [cargoRef],
    );
    return rows;
  }

}

/** Apac cargo tariff reports on for the nightly close. */
export function isApacCargoTariffWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo tariff reports on for the monthly bordereau. */
export function isApacCargoTariffWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo tariff reports on when the surveyor report arrives. */
export function isApacCargoTariffWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

