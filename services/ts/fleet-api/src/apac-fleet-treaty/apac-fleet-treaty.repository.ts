// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-treaty - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacFleetTreaty } from './apac-fleet-treaty.model';

export class ApacFleetTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<ApacFleetTreaty[]> {
    const { rows } = await this.pool.query<ApacFleetTreaty>(
      'SELECT treaty_no AS "treatyNo", fleet_ref AS "fleetRef", surveyor_ref AS "surveyorRef", vessel_name AS "vesselName" FROM qnm.apac_fleet_treaty WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<ApacFleetTreaty[]> {
    const { rows } = await this.pool.query<ApacFleetTreaty>(
      'SELECT treaty_no AS "treatyNo", fleet_ref AS "fleetRef", surveyor_ref AS "surveyorRef", vessel_name AS "vesselName" FROM qnm.apac_fleet_treaty WHERE cargo_class = $1 ORDER BY fleet_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ApacFleetTreaty[]> {
    const { rows } = await this.pool.query<ApacFleetTreaty>(
      'SELECT treaty_no AS "treatyNo", fleet_ref AS "fleetRef", surveyor_ref AS "surveyorRef", vessel_name AS "vesselName" FROM qnm.apac_fleet_treaty WHERE broker_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Apac fleet treaty reconciles for the nightly close. */
export function isApacFleetTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet treaty reconciles before it reaches the ledger. */
export function isApacFleetTreatyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet treaty flags when the vessel changes flag. */
export function isApacFleetTreatyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet treaty recalculates so finance can reconcile. */
export function isApacFleetTreatyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet treaty screens when the surveyor report arrives. */
export function isApacFleetTreatyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet treaty posts ahead of the audit cut-off. */
export function isApacFleetTreatyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet treaty enriches before it reaches the ledger. */
export function isApacFleetTreatyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet treaty reports on so finance can reconcile. */
export function isApacFleetTreatyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

