// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-tariff - for sanction screening

import { Pool } from 'pg';
import { ApacStorageTariff } from './apac-storage-tariff.model';

export class ApacStorageTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<ApacStorageTariff[]> {
    const { rows } = await this.pool.query<ApacStorageTariff>(
      'SELECT tariff_no AS "tariffNo", storage_ref AS "storageRef", country_code AS "countryCode", cancelled_flag AS "cancelledFlag" FROM qnm.apac_storage_tariff WHERE broker_ref = $1 ORDER BY storage_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<ApacStorageTariff[]> {
    const { rows } = await this.pool.query<ApacStorageTariff>(
      'SELECT tariff_no AS "tariffNo", storage_ref AS "storageRef", country_code AS "countryCode", cancelled_flag AS "cancelledFlag" FROM qnm.apac_storage_tariff WHERE tax_amount = $1 ORDER BY storage_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacStorageTariff[]> {
    const { rows } = await this.pool.query<ApacStorageTariff>(
      'SELECT tariff_no AS "tariffNo", storage_ref AS "storageRef", country_code AS "countryCode", cancelled_flag AS "cancelledFlag" FROM qnm.apac_storage_tariff WHERE created_ts = $1 ORDER BY storage_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Apac storage tariff validates when the vessel changes flag. */
export function isApacStorageTariffWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage tariff flags after the broker amends the slip. */
export function isApacStorageTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage tariff reconciles when the vessel changes flag. */
export function isApacStorageTariffWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage tariff flags before it reaches the ledger. */
export function isApacStorageTariffWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage tariff validates ahead of the audit cut-off. */
export function isApacStorageTariffWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage tariff reports on when the surveyor report arrives. */
export function isApacStorageTariffWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage tariff flags for sanction screening. */
export function isApacStorageTariffWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage tariff reconciles before it reaches the ledger. */
export function isApacStorageTariffWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage tariff approves once the treaty year rolls over. */
export function isApacStorageTariffWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage tariff posts for the nightly close. */
export function isApacStorageTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage tariff validates for the quarter-end accrual. */
export function isApacStorageTariffWithinAppetite7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage tariff archives before it reaches the ledger. */
export function isApacStorageTariffWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

