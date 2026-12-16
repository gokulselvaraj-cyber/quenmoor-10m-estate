// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-port - after the broker amends the slip

import { Pool } from 'pg';
import { ApacCargoPort } from './apac-cargo-port.model';

export class ApacCargoPortRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<ApacCargoPort[]> {
    const { rows } = await this.pool.query<ApacCargoPort>(
      'SELECT port_no AS "portNo", cargo_ref AS "cargoRef", voyage_ref AS "voyageRef", rate_pct AS "ratePct" FROM qnm.apac_cargo_port WHERE net_amount = $1 ORDER BY cargo_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<ApacCargoPort[]> {
    const { rows } = await this.pool.query<ApacCargoPort>(
      'SELECT port_no AS "portNo", cargo_ref AS "cargoRef", voyage_ref AS "voyageRef", rate_pct AS "ratePct" FROM qnm.apac_cargo_port WHERE surveyor_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<ApacCargoPort[]> {
    const { rows } = await this.pool.query<ApacCargoPort>(
      'SELECT port_no AS "portNo", cargo_ref AS "cargoRef", voyage_ref AS "voyageRef", rate_pct AS "ratePct" FROM qnm.apac_cargo_port WHERE currency_code = $1 ORDER BY cargo_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

}

/** Apac cargo port reverses once the treaty year rolls over. */
export function isApacCargoPortWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo port extracts for the claims handler queue. */
export function isApacCargoPortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo port validates once the treaty year rolls over. */
export function isApacCargoPortWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo port posts once the treaty year rolls over. */
export function isApacCargoPortWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo port approves before it reaches the ledger. */
export function isApacCargoPortWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo port validates for the nightly close. */
export function isApacCargoPortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo port re-rates after the broker amends the slip. */
export function isApacCargoPortWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo port loads so finance can reconcile. */
export function isApacCargoPortWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo port flags after the broker amends the slip. */
export function isApacCargoPortWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo port archives for the nightly close. */
export function isApacCargoPortWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo port extracts for sanction screening. */
export function isApacCargoPortWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo port reconciles ahead of the audit cut-off. */
export function isApacCargoPortWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

