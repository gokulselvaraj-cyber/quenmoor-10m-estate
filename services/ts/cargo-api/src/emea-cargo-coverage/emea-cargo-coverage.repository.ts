// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-coverage - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaCargoCoverage } from './emea-cargo-coverage.model';

export class EmeaCargoCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoRef(cargoRef: string): Promise<EmeaCargoCoverage[]> {
    const { rows } = await this.pool.query<EmeaCargoCoverage>(
      'SELECT coverage_no AS "coverageNo", cargo_ref AS "cargoRef", gross_weight_kg AS "grossWeightKg", insured_name AS "insuredName" FROM qnm.emea_cargo_coverage WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoRef],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaCargoCoverage[]> {
    const { rows } = await this.pool.query<EmeaCargoCoverage>(
      'SELECT coverage_no AS "coverageNo", cargo_ref AS "cargoRef", gross_weight_kg AS "grossWeightKg", insured_name AS "insuredName" FROM qnm.emea_cargo_coverage WHERE broker_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaCargoCoverage[]> {
    const { rows } = await this.pool.query<EmeaCargoCoverage>(
      'SELECT coverage_no AS "coverageNo", cargo_ref AS "cargoRef", gross_weight_kg AS "grossWeightKg", insured_name AS "insuredName" FROM qnm.emea_cargo_coverage WHERE gross_weight_kg = $1 ORDER BY cargo_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Emea cargo coverage loads once the treaty year rolls over. */
export function isEmeaCargoCoverageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo coverage allocates so finance can reconcile. */
export function isEmeaCargoCoverageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

