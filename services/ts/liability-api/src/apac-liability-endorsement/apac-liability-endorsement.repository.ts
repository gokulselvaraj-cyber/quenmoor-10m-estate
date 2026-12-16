// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-endorsement - for the monthly bordereau

import { Pool } from 'pg';
import { ApacLiabilityEndorsement } from './apac-liability-endorsement.model';

export class ApacLiabilityEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<ApacLiabilityEndorsement[]> {
    const { rows } = await this.pool.query<ApacLiabilityEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", liability_ref AS "liabilityRef", port_of_discharge AS "portOfDischarge", container_count AS "containerCount" FROM qnm.apac_liability_endorsement WHERE expiry_date = $1 ORDER BY liability_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<ApacLiabilityEndorsement[]> {
    const { rows } = await this.pool.query<ApacLiabilityEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", liability_ref AS "liabilityRef", port_of_discharge AS "portOfDischarge", container_count AS "containerCount" FROM qnm.apac_liability_endorsement WHERE currency_code = $1 ORDER BY liability_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ApacLiabilityEndorsement[]> {
    const { rows } = await this.pool.query<ApacLiabilityEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", liability_ref AS "liabilityRef", port_of_discharge AS "portOfDischarge", container_count AS "containerCount" FROM qnm.apac_liability_endorsement WHERE net_amount = $1 ORDER BY liability_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

}

/** Apac liability endorsement extracts before it reaches the ledger. */
export function isApacLiabilityEndorsementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement loads for the claims handler queue. */
export function isApacLiabilityEndorsementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement allocates for the claims handler queue. */
export function isApacLiabilityEndorsementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement archives for sanction screening. */
export function isApacLiabilityEndorsementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement reports on when the vessel changes flag. */
export function isApacLiabilityEndorsementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement reports on for the monthly bordereau. */
export function isApacLiabilityEndorsementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

