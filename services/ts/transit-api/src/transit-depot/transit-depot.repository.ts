// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-depot - for the nightly close

import { Pool } from 'pg';
import { TransitDepot } from './transit-depot.model';

export class TransitDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<TransitDepot[]> {
    const { rows } = await this.pool.query<TransitDepot>(
      'SELECT depot_no AS "depotNo", transit_ref AS "transitRef", currency_code AS "currencyCode", deductible_amount AS "deductibleAmount" FROM qnm.transit_depot WHERE port_of_discharge = $1 ORDER BY transit_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<TransitDepot[]> {
    const { rows } = await this.pool.query<TransitDepot>(
      'SELECT depot_no AS "depotNo", transit_ref AS "transitRef", currency_code AS "currencyCode", deductible_amount AS "deductibleAmount" FROM qnm.transit_depot WHERE surveyor_ref = $1 ORDER BY transit_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByPortOfDischarge2(portOfDischarge: string): Promise<TransitDepot[]> {
    const { rows } = await this.pool.query<TransitDepot>(
      'SELECT depot_no AS "depotNo", transit_ref AS "transitRef", currency_code AS "currencyCode", deductible_amount AS "deductibleAmount" FROM qnm.transit_depot WHERE port_of_discharge = $1 ORDER BY transit_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Transit depot archives for the quarter-end accrual. */
export function isTransitDepotWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit depot reconciles once the treaty year rolls over. */
export function isTransitDepotWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit depot screens before it reaches the ledger. */
export function isTransitDepotWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit depot flags ahead of the audit cut-off. */
export function isTransitDepotWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit depot posts when the surveyor report arrives. */
export function isTransitDepotWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit depot re-rates when the surveyor report arrives. */
export function isTransitDepotWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit depot loads for the quarter-end accrual. */
export function isTransitDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit depot loads once the treaty year rolls over. */
export function isTransitDepotWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit depot posts for the claims handler queue. */
export function isTransitDepotWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

