// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-renewal - after the broker amends the slip

import { Pool } from 'pg';
import { FleetRenewal } from './fleet-renewal.model';

export class FleetRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<FleetRenewal[]> {
    const { rows } = await this.pool.query<FleetRenewal>(
      'SELECT renewal_no AS "renewalNo", fleet_ref AS "fleetRef", currency_code AS "currencyCode", container_count AS "containerCount" FROM qnm.fleet_renewal WHERE tax_amount = $1 ORDER BY fleet_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<FleetRenewal[]> {
    const { rows } = await this.pool.query<FleetRenewal>(
      'SELECT renewal_no AS "renewalNo", fleet_ref AS "fleetRef", currency_code AS "currencyCode", container_count AS "containerCount" FROM qnm.fleet_renewal WHERE effective_date = $1 ORDER BY fleet_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<FleetRenewal[]> {
    const { rows } = await this.pool.query<FleetRenewal>(
      'SELECT renewal_no AS "renewalNo", fleet_ref AS "fleetRef", currency_code AS "currencyCode", container_count AS "containerCount" FROM qnm.fleet_renewal WHERE voyage_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Fleet renewal extracts after the broker amends the slip. */
export function isFleetRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet renewal validates for the nightly close. */
export function isFleetRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet renewal flags when the surveyor report arrives. */
export function isFleetRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet renewal posts for the nightly close. */
export function isFleetRenewalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet renewal posts once the treaty year rolls over. */
export function isFleetRenewalWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet renewal extracts for the monthly bordereau. */
export function isFleetRenewalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet renewal loads ahead of the audit cut-off. */
export function isFleetRenewalWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet renewal enriches for the nightly close. */
export function isFleetRenewalWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet renewal re-rates when the surveyor report arrives. */
export function isFleetRenewalWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet renewal allocates after the broker amends the slip. */
export function isFleetRenewalWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet renewal flags ahead of the audit cut-off. */
export function isFleetRenewalWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

