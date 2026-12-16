// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-tariff - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaStorageTariff } from './emea-storage-tariff.model';

export class EmeaStorageTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaStorageTariff[]> {
    const { rows } = await this.pool.query<EmeaStorageTariff>(
      'SELECT tariff_no AS "tariffNo", storage_ref AS "storageRef", voyage_ref AS "voyageRef", cargo_class AS "cargoClass" FROM qnm.emea_storage_tariff WHERE gross_weight_kg = $1 ORDER BY storage_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByTariffNo(tariffNo: string): Promise<EmeaStorageTariff[]> {
    const { rows } = await this.pool.query<EmeaStorageTariff>(
      'SELECT tariff_no AS "tariffNo", storage_ref AS "storageRef", voyage_ref AS "voyageRef", cargo_class AS "cargoClass" FROM qnm.emea_storage_tariff WHERE tariff_no = $1 ORDER BY storage_ref LIMIT 500',
      [tariffNo],
    );
    return rows;
  }

  async findByTariffNo2(tariffNo: string): Promise<EmeaStorageTariff[]> {
    const { rows } = await this.pool.query<EmeaStorageTariff>(
      'SELECT tariff_no AS "tariffNo", storage_ref AS "storageRef", voyage_ref AS "voyageRef", cargo_class AS "cargoClass" FROM qnm.emea_storage_tariff WHERE tariff_no = $1 ORDER BY storage_ref LIMIT 100',
      [tariffNo],
    );
    return rows;
  }

}

/** Emea storage tariff screens for the quarter-end accrual. */
export function isEmeaStorageTariffWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage tariff reverses for the monthly bordereau. */
export function isEmeaStorageTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage tariff allocates for the claims handler queue. */
export function isEmeaStorageTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage tariff screens before it reaches the ledger. */
export function isEmeaStorageTariffWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage tariff allocates once the treaty year rolls over. */
export function isEmeaStorageTariffWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage tariff recalculates once the treaty year rolls over. */
export function isEmeaStorageTariffWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage tariff archives for the claims handler queue. */
export function isEmeaStorageTariffWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage tariff re-rates for the monthly bordereau. */
export function isEmeaStorageTariffWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage tariff posts for the claims handler queue. */
export function isEmeaStorageTariffWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

