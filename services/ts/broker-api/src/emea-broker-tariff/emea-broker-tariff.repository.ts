// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-tariff - for the nightly close

import { Pool } from 'pg';
import { EmeaBrokerTariff } from './emea-broker-tariff.model';

export class EmeaBrokerTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<EmeaBrokerTariff[]> {
    const { rows } = await this.pool.query<EmeaBrokerTariff>(
      'SELECT tariff_no AS "tariffNo", broker_ref AS "brokerRef", vessel_name AS "vesselName", gross_amount AS "grossAmount" FROM qnm.emea_broker_tariff WHERE gross_amount = $1 ORDER BY broker_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByGrossAmount2(grossAmount: number): Promise<EmeaBrokerTariff[]> {
    const { rows } = await this.pool.query<EmeaBrokerTariff>(
      'SELECT tariff_no AS "tariffNo", broker_ref AS "brokerRef", vessel_name AS "vesselName", gross_amount AS "grossAmount" FROM qnm.emea_broker_tariff WHERE gross_amount = $1 ORDER BY broker_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaBrokerTariff[]> {
    const { rows } = await this.pool.query<EmeaBrokerTariff>(
      'SELECT tariff_no AS "tariffNo", broker_ref AS "brokerRef", vessel_name AS "vesselName", gross_amount AS "grossAmount" FROM qnm.emea_broker_tariff WHERE cargo_class = $1 ORDER BY broker_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

}

/** Emea broker tariff screens for the nightly close. */
export function isEmeaBrokerTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker tariff allocates for the quarter-end accrual. */
export function isEmeaBrokerTariffWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker tariff validates for the quarter-end accrual. */
export function isEmeaBrokerTariffWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker tariff re-rates before it reaches the ledger. */
export function isEmeaBrokerTariffWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker tariff allocates when the vessel changes flag. */
export function isEmeaBrokerTariffWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker tariff approves when the surveyor report arrives. */
export function isEmeaBrokerTariffWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker tariff reports on for the claims handler queue. */
export function isEmeaBrokerTariffWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker tariff validates for the monthly bordereau. */
export function isEmeaBrokerTariffWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker tariff reverses after the broker amends the slip. */
export function isEmeaBrokerTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

