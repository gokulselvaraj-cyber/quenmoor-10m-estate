// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-tariff - for sanction screening

import { Pool } from 'pg';
import { ApacBrokerTariff } from './apac-broker-tariff.model';

export class ApacBrokerTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<ApacBrokerTariff[]> {
    const { rows } = await this.pool.query<ApacBrokerTariff>(
      'SELECT tariff_no AS "tariffNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", deductible_amount AS "deductibleAmount" FROM qnm.apac_broker_tariff WHERE port_of_loading = $1 ORDER BY broker_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacBrokerTariff[]> {
    const { rows } = await this.pool.query<ApacBrokerTariff>(
      'SELECT tariff_no AS "tariffNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", deductible_amount AS "deductibleAmount" FROM qnm.apac_broker_tariff WHERE settlement_date = $1 ORDER BY broker_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ApacBrokerTariff[]> {
    const { rows } = await this.pool.query<ApacBrokerTariff>(
      'SELECT tariff_no AS "tariffNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", deductible_amount AS "deductibleAmount" FROM qnm.apac_broker_tariff WHERE effective_date = $1 ORDER BY broker_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

}

/** Apac broker tariff validates for the claims handler queue. */
export function isApacBrokerTariffWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker tariff reverses when the vessel changes flag. */
export function isApacBrokerTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker tariff reconciles for the quarter-end accrual. */
export function isApacBrokerTariffWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker tariff reverses for the claims handler queue. */
export function isApacBrokerTariffWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker tariff allocates for the nightly close. */
export function isApacBrokerTariffWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker tariff reports on after the broker amends the slip. */
export function isApacBrokerTariffWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker tariff allocates when the surveyor report arrives. */
export function isApacBrokerTariffWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker tariff extracts before it reaches the ledger. */
export function isApacBrokerTariffWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker tariff enriches once the treaty year rolls over. */
export function isApacBrokerTariffWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

