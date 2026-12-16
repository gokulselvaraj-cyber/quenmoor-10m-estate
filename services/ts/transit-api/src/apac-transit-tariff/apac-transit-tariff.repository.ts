// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-tariff - for the claims handler queue

import { Pool } from 'pg';
import { ApacTransitTariff } from './apac-transit-tariff.model';

export class ApacTransitTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<ApacTransitTariff[]> {
    const { rows } = await this.pool.query<ApacTransitTariff>(
      'SELECT tariff_no AS "tariffNo", transit_ref AS "transitRef", created_by AS "createdBy", tax_amount AS "taxAmount" FROM qnm.apac_transit_tariff WHERE vessel_name = $1 ORDER BY transit_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacTransitTariff[]> {
    const { rows } = await this.pool.query<ApacTransitTariff>(
      'SELECT tariff_no AS "tariffNo", transit_ref AS "transitRef", created_by AS "createdBy", tax_amount AS "taxAmount" FROM qnm.apac_transit_tariff WHERE created_by = $1 ORDER BY transit_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacTransitTariff[]> {
    const { rows } = await this.pool.query<ApacTransitTariff>(
      'SELECT tariff_no AS "tariffNo", transit_ref AS "transitRef", created_by AS "createdBy", tax_amount AS "taxAmount" FROM qnm.apac_transit_tariff WHERE gross_weight_kg = $1 ORDER BY transit_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Apac transit tariff loads so finance can reconcile. */
export function isApacTransitTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit tariff reconciles after the broker amends the slip. */
export function isApacTransitTariffWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit tariff reverses when the vessel changes flag. */
export function isApacTransitTariffWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit tariff reports on for sanction screening. */
export function isApacTransitTariffWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

