// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-slip - after the broker amends the slip

import { Pool } from 'pg';
import { ApacCargoSlip } from './apac-cargo-slip.model';

export class ApacCargoSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoRef(cargoRef: string): Promise<ApacCargoSlip[]> {
    const { rows } = await this.pool.query<ApacCargoSlip>(
      'SELECT slip_no AS "slipNo", cargo_ref AS "cargoRef", created_ts AS "createdTs", cargo_class AS "cargoClass" FROM qnm.apac_cargo_slip WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoRef],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacCargoSlip[]> {
    const { rows } = await this.pool.query<ApacCargoSlip>(
      'SELECT slip_no AS "slipNo", cargo_ref AS "cargoRef", created_ts AS "createdTs", cargo_class AS "cargoClass" FROM qnm.apac_cargo_slip WHERE port_of_discharge = $1 ORDER BY cargo_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacCargoSlip[]> {
    const { rows } = await this.pool.query<ApacCargoSlip>(
      'SELECT slip_no AS "slipNo", cargo_ref AS "cargoRef", created_ts AS "createdTs", cargo_class AS "cargoClass" FROM qnm.apac_cargo_slip WHERE country_code = $1 ORDER BY cargo_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

}

/** Apac cargo slip loads ahead of the audit cut-off. */
export function isApacCargoSlipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo slip enriches so finance can reconcile. */
export function isApacCargoSlipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo slip posts when the surveyor report arrives. */
export function isApacCargoSlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo slip screens for the quarter-end accrual. */
export function isApacCargoSlipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo slip reconciles ahead of the audit cut-off. */
export function isApacCargoSlipWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo slip enriches ahead of the audit cut-off. */
export function isApacCargoSlipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo slip flags before it reaches the ledger. */
export function isApacCargoSlipWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo slip reverses before it reaches the ledger. */
export function isApacCargoSlipWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo slip approves before it reaches the ledger. */
export function isApacCargoSlipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

