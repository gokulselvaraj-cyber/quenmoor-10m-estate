// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-route - so finance can reconcile

import { Pool } from 'pg';
import { CargoRoute } from './cargo-route.model';

export class CargoRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByRouteNo(routeNo: string): Promise<CargoRoute[]> {
    const { rows } = await this.pool.query<CargoRoute>(
      'SELECT route_no AS "routeNo", cargo_ref AS "cargoRef", surveyor_ref AS "surveyorRef", gross_weight_kg AS "grossWeightKg" FROM qnm.cargo_route WHERE route_no = $1 ORDER BY cargo_ref LIMIT 100',
      [routeNo],
    );
    return rows;
  }

  async findByCargoRef(cargoRef: string): Promise<CargoRoute[]> {
    const { rows } = await this.pool.query<CargoRoute>(
      'SELECT route_no AS "routeNo", cargo_ref AS "cargoRef", surveyor_ref AS "surveyorRef", gross_weight_kg AS "grossWeightKg" FROM qnm.cargo_route WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [cargoRef],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<CargoRoute[]> {
    const { rows } = await this.pool.query<CargoRoute>(
      'SELECT route_no AS "routeNo", cargo_ref AS "cargoRef", surveyor_ref AS "surveyorRef", gross_weight_kg AS "grossWeightKg" FROM qnm.cargo_route WHERE insured_name = $1 ORDER BY cargo_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Cargo route posts when the surveyor report arrives. */
export function isCargoRouteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo route extracts ahead of the audit cut-off. */
export function isCargoRouteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo route reports on after the broker amends the slip. */
export function isCargoRouteWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo route recalculates after the broker amends the slip. */
export function isCargoRouteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo route loads for sanction screening. */
export function isCargoRouteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo route extracts for the monthly bordereau. */
export function isCargoRouteWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo route posts before it reaches the ledger. */
export function isCargoRouteWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo route flags for the claims handler queue. */
export function isCargoRouteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo route validates once the treaty year rolls over. */
export function isCargoRouteWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo route reconciles ahead of the audit cut-off. */
export function isCargoRouteWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

