// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-tariff - ahead of the audit cut-off

import { Pool } from 'pg';
import { BrokerTariff } from './broker-tariff.model';

export class BrokerTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<BrokerTariff[]> {
    const { rows } = await this.pool.query<BrokerTariff>(
      'SELECT tariff_no AS "tariffNo", broker_ref AS "brokerRef", reserve_amount AS "reserveAmount", quantity AS "quantity" FROM qnm.broker_tariff WHERE cargo_class = $1 ORDER BY broker_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<BrokerTariff[]> {
    const { rows } = await this.pool.query<BrokerTariff>(
      'SELECT tariff_no AS "tariffNo", broker_ref AS "brokerRef", reserve_amount AS "reserveAmount", quantity AS "quantity" FROM qnm.broker_tariff WHERE port_of_discharge = $1 ORDER BY broker_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<BrokerTariff[]> {
    const { rows } = await this.pool.query<BrokerTariff>(
      'SELECT tariff_no AS "tariffNo", broker_ref AS "brokerRef", reserve_amount AS "reserveAmount", quantity AS "quantity" FROM qnm.broker_tariff WHERE reserve_amount = $1 ORDER BY broker_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Broker tariff validates for the nightly close. */
export function isBrokerTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker tariff enriches before it reaches the ledger. */
export function isBrokerTariffWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker tariff flags for the monthly bordereau. */
export function isBrokerTariffWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

