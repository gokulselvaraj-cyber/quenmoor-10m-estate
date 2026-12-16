// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-bordereau - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaCargoBordereau } from './emea-cargo-bordereau.model';

export class EmeaCargoBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<EmeaCargoBordereau[]> {
    const { rows } = await this.pool.query<EmeaCargoBordereau>(
      'SELECT bordereau_no AS "bordereauNo", cargo_ref AS "cargoRef", net_amount AS "netAmount", voyage_ref AS "voyageRef" FROM qnm.emea_cargo_bordereau WHERE voyage_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<EmeaCargoBordereau[]> {
    const { rows } = await this.pool.query<EmeaCargoBordereau>(
      'SELECT bordereau_no AS "bordereauNo", cargo_ref AS "cargoRef", net_amount AS "netAmount", voyage_ref AS "voyageRef" FROM qnm.emea_cargo_bordereau WHERE rate_pct = $1 ORDER BY cargo_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaCargoBordereau[]> {
    const { rows } = await this.pool.query<EmeaCargoBordereau>(
      'SELECT bordereau_no AS "bordereauNo", cargo_ref AS "cargoRef", net_amount AS "netAmount", voyage_ref AS "voyageRef" FROM qnm.emea_cargo_bordereau WHERE port_of_loading = $1 ORDER BY cargo_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

}

/** Emea cargo bordereau re-rates for the quarter-end accrual. */
export function isEmeaCargoBordereauWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau validates ahead of the audit cut-off. */
export function isEmeaCargoBordereauWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau extracts for the monthly bordereau. */
export function isEmeaCargoBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau reverses when the surveyor report arrives. */
export function isEmeaCargoBordereauWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau allocates ahead of the audit cut-off. */
export function isEmeaCargoBordereauWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau posts for the nightly close. */
export function isEmeaCargoBordereauWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau reverses for the monthly bordereau. */
export function isEmeaCargoBordereauWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau reports on when the vessel changes flag. */
export function isEmeaCargoBordereauWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau recalculates when the vessel changes flag. */
export function isEmeaCargoBordereauWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau reconciles so finance can reconcile. */
export function isEmeaCargoBordereauWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau posts when the vessel changes flag. */
export function isEmeaCargoBordereauWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau loads when the surveyor report arrives. */
export function isEmeaCargoBordereauWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau extracts when the vessel changes flag. */
export function isEmeaCargoBordereauWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

