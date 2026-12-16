// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-deductible - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaTransitDeductible } from './emea-transit-deductible.model';

export class EmeaTransitDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<EmeaTransitDeductible[]> {
    const { rows } = await this.pool.query<EmeaTransitDeductible>(
      'SELECT deductible_no AS "deductibleNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", vessel_name AS "vesselName" FROM qnm.emea_transit_deductible WHERE voyage_ref = $1 ORDER BY transit_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByTransitRef(transitRef: string): Promise<EmeaTransitDeductible[]> {
    const { rows } = await this.pool.query<EmeaTransitDeductible>(
      'SELECT deductible_no AS "deductibleNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", vessel_name AS "vesselName" FROM qnm.emea_transit_deductible WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 500',
      [transitRef],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<EmeaTransitDeductible[]> {
    const { rows } = await this.pool.query<EmeaTransitDeductible>(
      'SELECT deductible_no AS "deductibleNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", vessel_name AS "vesselName" FROM qnm.emea_transit_deductible WHERE vessel_name = $1 ORDER BY transit_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

}

/** Emea transit deductible validates for sanction screening. */
export function isEmeaTransitDeductibleWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit deductible posts for the quarter-end accrual. */
export function isEmeaTransitDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit deductible loads once the treaty year rolls over. */
export function isEmeaTransitDeductibleWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit deductible loads once the treaty year rolls over. */
export function isEmeaTransitDeductibleWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit deductible archives before it reaches the ledger. */
export function isEmeaTransitDeductibleWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit deductible validates once the treaty year rolls over. */
export function isEmeaTransitDeductibleWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit deductible screens for sanction screening. */
export function isEmeaTransitDeductibleWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit deductible archives for sanction screening. */
export function isEmeaTransitDeductibleWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

