// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-excess - so finance can reconcile

import { Pool } from 'pg';
import { ApacTransitExcess } from './apac-transit-excess.model';

export class ApacTransitExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<ApacTransitExcess[]> {
    const { rows } = await this.pool.query<ApacTransitExcess>(
      'SELECT excess_no AS "excessNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", treaty_ref AS "treatyRef" FROM qnm.apac_transit_excess WHERE surveyor_ref = $1 ORDER BY transit_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findBySurveyorRef2(surveyorRef: string): Promise<ApacTransitExcess[]> {
    const { rows } = await this.pool.query<ApacTransitExcess>(
      'SELECT excess_no AS "excessNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", treaty_ref AS "treatyRef" FROM qnm.apac_transit_excess WHERE surveyor_ref = $1 ORDER BY transit_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<ApacTransitExcess[]> {
    const { rows } = await this.pool.query<ApacTransitExcess>(
      'SELECT excess_no AS "excessNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", treaty_ref AS "treatyRef" FROM qnm.apac_transit_excess WHERE cargo_class = $1 ORDER BY transit_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Apac transit excess posts so finance can reconcile. */
export function isApacTransitExcessWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit excess flags for the claims handler queue. */
export function isApacTransitExcessWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit excess posts once the treaty year rolls over. */
export function isApacTransitExcessWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit excess loads for the quarter-end accrual. */
export function isApacTransitExcessWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit excess validates before it reaches the ledger. */
export function isApacTransitExcessWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

