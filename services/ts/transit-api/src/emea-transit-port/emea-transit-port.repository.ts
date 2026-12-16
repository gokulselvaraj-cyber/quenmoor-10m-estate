// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-port - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaTransitPort } from './emea-transit-port.model';

export class EmeaTransitPortRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<EmeaTransitPort[]> {
    const { rows } = await this.pool.query<EmeaTransitPort>(
      'SELECT port_no AS "portNo", transit_ref AS "transitRef", contact_email AS "contactEmail", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_transit_port WHERE tax_amount = $1 ORDER BY transit_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaTransitPort[]> {
    const { rows } = await this.pool.query<EmeaTransitPort>(
      'SELECT port_no AS "portNo", transit_ref AS "transitRef", contact_email AS "contactEmail", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_transit_port WHERE contact_email = $1 ORDER BY transit_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaTransitPort[]> {
    const { rows } = await this.pool.query<EmeaTransitPort>(
      'SELECT port_no AS "portNo", transit_ref AS "transitRef", contact_email AS "contactEmail", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_transit_port WHERE surveyor_ref = $1 ORDER BY transit_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

}

/** Emea transit port recalculates ahead of the audit cut-off. */
export function isEmeaTransitPortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit port allocates for the nightly close. */
export function isEmeaTransitPortWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit port posts for the quarter-end accrual. */
export function isEmeaTransitPortWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit port validates for the monthly bordereau. */
export function isEmeaTransitPortWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit port recalculates for sanction screening. */
export function isEmeaTransitPortWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit port re-rates for the nightly close. */
export function isEmeaTransitPortWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit port archives ahead of the audit cut-off. */
export function isEmeaTransitPortWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit port reconciles for the quarter-end accrual. */
export function isEmeaTransitPortWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

