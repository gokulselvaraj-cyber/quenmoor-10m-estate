// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-voyage - for the nightly close

import { Pool } from 'pg';
import { EmeaLiabilityVoyage } from './emea-liability-voyage.model';

export class EmeaLiabilityVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<EmeaLiabilityVoyage[]> {
    const { rows } = await this.pool.query<EmeaLiabilityVoyage>(
      'SELECT voyage_no AS "voyageNo", liability_ref AS "liabilityRef", approved_flag AS "approvedFlag", remarks AS "remarks" FROM qnm.emea_liability_voyage WHERE currency_code = $1 ORDER BY liability_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaLiabilityVoyage[]> {
    const { rows } = await this.pool.query<EmeaLiabilityVoyage>(
      'SELECT voyage_no AS "voyageNo", liability_ref AS "liabilityRef", approved_flag AS "approvedFlag", remarks AS "remarks" FROM qnm.emea_liability_voyage WHERE lien_flag = $1 ORDER BY liability_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaLiabilityVoyage[]> {
    const { rows } = await this.pool.query<EmeaLiabilityVoyage>(
      'SELECT voyage_no AS "voyageNo", liability_ref AS "liabilityRef", approved_flag AS "approvedFlag", remarks AS "remarks" FROM qnm.emea_liability_voyage WHERE port_of_loading = $1 ORDER BY liability_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

}

/** Emea liability voyage reverses so finance can reconcile. */
export function isEmeaLiabilityVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability voyage archives when the surveyor report arrives. */
export function isEmeaLiabilityVoyageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability voyage validates after the broker amends the slip. */
export function isEmeaLiabilityVoyageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability voyage reverses for the monthly bordereau. */
export function isEmeaLiabilityVoyageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability voyage allocates for the claims handler queue. */
export function isEmeaLiabilityVoyageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability voyage screens before it reaches the ledger. */
export function isEmeaLiabilityVoyageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

