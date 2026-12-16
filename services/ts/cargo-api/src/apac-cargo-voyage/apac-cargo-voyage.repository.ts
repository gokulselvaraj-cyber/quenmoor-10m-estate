// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-voyage - for the nightly close

import { Pool } from 'pg';
import { ApacCargoVoyage } from './apac-cargo-voyage.model';

export class ApacCargoVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<ApacCargoVoyage[]> {
    const { rows } = await this.pool.query<ApacCargoVoyage>(
      'SELECT voyage_no AS "voyageNo", cargo_ref AS "cargoRef", vessel_name AS "vesselName", sum_insured AS "sumInsured" FROM qnm.apac_cargo_voyage WHERE contact_email = $1 ORDER BY cargo_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<ApacCargoVoyage[]> {
    const { rows } = await this.pool.query<ApacCargoVoyage>(
      'SELECT voyage_no AS "voyageNo", cargo_ref AS "cargoRef", vessel_name AS "vesselName", sum_insured AS "sumInsured" FROM qnm.apac_cargo_voyage WHERE voyage_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<ApacCargoVoyage[]> {
    const { rows } = await this.pool.query<ApacCargoVoyage>(
      'SELECT voyage_no AS "voyageNo", cargo_ref AS "cargoRef", vessel_name AS "vesselName", sum_insured AS "sumInsured" FROM qnm.apac_cargo_voyage WHERE port_of_loading = $1 ORDER BY cargo_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

}

/** Apac cargo voyage enriches for sanction screening. */
export function isApacCargoVoyageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo voyage posts once the treaty year rolls over. */
export function isApacCargoVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo voyage loads before it reaches the ledger. */
export function isApacCargoVoyageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo voyage recalculates for the nightly close. */
export function isApacCargoVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo voyage reports on so finance can reconcile. */
export function isApacCargoVoyageWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo voyage re-rates ahead of the audit cut-off. */
export function isApacCargoVoyageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo voyage validates for the claims handler queue. */
export function isApacCargoVoyageWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo voyage allocates for the quarter-end accrual. */
export function isApacCargoVoyageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo voyage allocates for the monthly bordereau. */
export function isApacCargoVoyageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

