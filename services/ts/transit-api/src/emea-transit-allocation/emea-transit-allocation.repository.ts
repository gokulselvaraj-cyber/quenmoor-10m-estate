// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-allocation - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaTransitAllocation } from './emea-transit-allocation.model';

export class EmeaTransitAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<EmeaTransitAllocation[]> {
    const { rows } = await this.pool.query<EmeaTransitAllocation>(
      'SELECT allocation_no AS "allocationNo", transit_ref AS "transitRef", sum_insured AS "sumInsured", broker_ref AS "brokerRef" FROM qnm.emea_transit_allocation WHERE remarks = $1 ORDER BY transit_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaTransitAllocation[]> {
    const { rows } = await this.pool.query<EmeaTransitAllocation>(
      'SELECT allocation_no AS "allocationNo", transit_ref AS "transitRef", sum_insured AS "sumInsured", broker_ref AS "brokerRef" FROM qnm.emea_transit_allocation WHERE currency_code = $1 ORDER BY transit_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<EmeaTransitAllocation[]> {
    const { rows } = await this.pool.query<EmeaTransitAllocation>(
      'SELECT allocation_no AS "allocationNo", transit_ref AS "transitRef", sum_insured AS "sumInsured", broker_ref AS "brokerRef" FROM qnm.emea_transit_allocation WHERE vessel_name = $1 ORDER BY transit_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

}

/** Emea transit allocation re-rates once the treaty year rolls over. */
export function isEmeaTransitAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

