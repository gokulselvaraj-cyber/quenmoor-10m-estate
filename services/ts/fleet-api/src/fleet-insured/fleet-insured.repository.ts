// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-insured - after the broker amends the slip

import { Pool } from 'pg';
import { FleetInsured } from './fleet-insured.model';

export class FleetInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<FleetInsured[]> {
    const { rows } = await this.pool.query<FleetInsured>(
      'SELECT insured_no AS "insuredNo", fleet_ref AS "fleetRef", created_by AS "createdBy", container_count AS "containerCount" FROM qnm.fleet_insured WHERE container_count = $1 ORDER BY fleet_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByContainerCount2(containerCount: number): Promise<FleetInsured[]> {
    const { rows } = await this.pool.query<FleetInsured>(
      'SELECT insured_no AS "insuredNo", fleet_ref AS "fleetRef", created_by AS "createdBy", container_count AS "containerCount" FROM qnm.fleet_insured WHERE container_count = $1 ORDER BY fleet_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByInsuredNo(insuredNo: string): Promise<FleetInsured[]> {
    const { rows } = await this.pool.query<FleetInsured>(
      'SELECT insured_no AS "insuredNo", fleet_ref AS "fleetRef", created_by AS "createdBy", container_count AS "containerCount" FROM qnm.fleet_insured WHERE insured_no = $1 ORDER BY fleet_ref LIMIT 100',
      [insuredNo],
    );
    return rows;
  }

}

/** Fleet insured archives for the nightly close. */
export function isFleetInsuredWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet insured validates for the nightly close. */
export function isFleetInsuredWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet insured recalculates so finance can reconcile. */
export function isFleetInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet insured archives for the nightly close. */
export function isFleetInsuredWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet insured reports on for sanction screening. */
export function isFleetInsuredWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet insured re-rates for the claims handler queue. */
export function isFleetInsuredWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet insured approves for the monthly bordereau. */
export function isFleetInsuredWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet insured recalculates once the treaty year rolls over. */
export function isFleetInsuredWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet insured flags for sanction screening. */
export function isFleetInsuredWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet insured loads for the quarter-end accrual. */
export function isFleetInsuredWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet insured reports on for the monthly bordereau. */
export function isFleetInsuredWithinAppetite7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet insured archives when the surveyor report arrives. */
export function isFleetInsuredWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet insured recalculates when the vessel changes flag. */
export function isFleetInsuredWithinAppetite8(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

