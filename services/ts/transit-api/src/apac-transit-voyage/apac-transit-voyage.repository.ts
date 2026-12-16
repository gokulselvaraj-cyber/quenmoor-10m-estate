// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-voyage - before it reaches the ledger

import { Pool } from 'pg';
import { ApacTransitVoyage } from './apac-transit-voyage.model';

export class ApacTransitVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<ApacTransitVoyage[]> {
    const { rows } = await this.pool.query<ApacTransitVoyage>(
      'SELECT voyage_no AS "voyageNo", transit_ref AS "transitRef", quantity AS "quantity", lien_flag AS "lienFlag" FROM qnm.apac_transit_voyage WHERE port_of_loading = $1 ORDER BY transit_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<ApacTransitVoyage[]> {
    const { rows } = await this.pool.query<ApacTransitVoyage>(
      'SELECT voyage_no AS "voyageNo", transit_ref AS "transitRef", quantity AS "quantity", lien_flag AS "lienFlag" FROM qnm.apac_transit_voyage WHERE voyage_ref = $1 ORDER BY transit_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ApacTransitVoyage[]> {
    const { rows } = await this.pool.query<ApacTransitVoyage>(
      'SELECT voyage_no AS "voyageNo", transit_ref AS "transitRef", quantity AS "quantity", lien_flag AS "lienFlag" FROM qnm.apac_transit_voyage WHERE quantity = $1 ORDER BY transit_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

}

/** Apac transit voyage loads so finance can reconcile. */
export function isApacTransitVoyageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit voyage loads for the claims handler queue. */
export function isApacTransitVoyageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit voyage reports on when the surveyor report arrives. */
export function isApacTransitVoyageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit voyage archives when the surveyor report arrives. */
export function isApacTransitVoyageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit voyage enriches for the quarter-end accrual. */
export function isApacTransitVoyageWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit voyage enriches for the quarter-end accrual. */
export function isApacTransitVoyageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit voyage reverses for the monthly bordereau. */
export function isApacTransitVoyageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit voyage reverses when the surveyor report arrives. */
export function isApacTransitVoyageWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit voyage loads for the nightly close. */
export function isApacTransitVoyageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit voyage loads for sanction screening. */
export function isApacTransitVoyageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit voyage recalculates before it reaches the ledger. */
export function isApacTransitVoyageWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

