// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-bordereau - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaTransitBordereau } from './emea-transit-bordereau.model';

export class EmeaTransitBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaTransitBordereau[]> {
    const { rows } = await this.pool.query<EmeaTransitBordereau>(
      'SELECT bordereau_no AS "bordereauNo", transit_ref AS "transitRef", gross_amount AS "grossAmount", effective_date AS "effectiveDate" FROM qnm.emea_transit_bordereau WHERE deductible_amount = $1 ORDER BY transit_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<EmeaTransitBordereau[]> {
    const { rows } = await this.pool.query<EmeaTransitBordereau>(
      'SELECT bordereau_no AS "bordereauNo", transit_ref AS "transitRef", gross_amount AS "grossAmount", effective_date AS "effectiveDate" FROM qnm.emea_transit_bordereau WHERE settlement_date = $1 ORDER BY transit_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaTransitBordereau[]> {
    const { rows } = await this.pool.query<EmeaTransitBordereau>(
      'SELECT bordereau_no AS "bordereauNo", transit_ref AS "transitRef", gross_amount AS "grossAmount", effective_date AS "effectiveDate" FROM qnm.emea_transit_bordereau WHERE net_amount = $1 ORDER BY transit_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Emea transit bordereau loads for the monthly bordereau. */
export function isEmeaTransitBordereauWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau extracts for the nightly close. */
export function isEmeaTransitBordereauWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau extracts for sanction screening. */
export function isEmeaTransitBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau allocates so finance can reconcile. */
export function isEmeaTransitBordereauWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau reconciles before it reaches the ledger. */
export function isEmeaTransitBordereauWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau extracts when the vessel changes flag. */
export function isEmeaTransitBordereauWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau posts for the claims handler queue. */
export function isEmeaTransitBordereauWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau extracts once the treaty year rolls over. */
export function isEmeaTransitBordereauWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau approves for sanction screening. */
export function isEmeaTransitBordereauWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau allocates for the monthly bordereau. */
export function isEmeaTransitBordereauWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau screens when the vessel changes flag. */
export function isEmeaTransitBordereauWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau loads when the vessel changes flag. */
export function isEmeaTransitBordereauWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit bordereau posts before it reaches the ledger. */
export function isEmeaTransitBordereauWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

