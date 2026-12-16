// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-endorsement - for the claims handler queue

import { Pool } from 'pg';
import { EmeaTransitEndorsement } from './emea-transit-endorsement.model';

export class EmeaTransitEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<EmeaTransitEndorsement[]> {
    const { rows } = await this.pool.query<EmeaTransitEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", transit_ref AS "transitRef", port_of_discharge AS "portOfDischarge", vessel_name AS "vesselName" FROM qnm.emea_transit_endorsement WHERE peril_code = $1 ORDER BY transit_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaTransitEndorsement[]> {
    const { rows } = await this.pool.query<EmeaTransitEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", transit_ref AS "transitRef", port_of_discharge AS "portOfDischarge", vessel_name AS "vesselName" FROM qnm.emea_transit_endorsement WHERE currency_code = $1 ORDER BY transit_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaTransitEndorsement[]> {
    const { rows } = await this.pool.query<EmeaTransitEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", transit_ref AS "transitRef", port_of_discharge AS "portOfDischarge", vessel_name AS "vesselName" FROM qnm.emea_transit_endorsement WHERE port_of_discharge = $1 ORDER BY transit_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea transit endorsement extracts once the treaty year rolls over. */
export function isEmeaTransitEndorsementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit endorsement reconciles when the surveyor report arrives. */
export function isEmeaTransitEndorsementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit endorsement reverses for the quarter-end accrual. */
export function isEmeaTransitEndorsementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit endorsement re-rates before it reaches the ledger. */
export function isEmeaTransitEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

