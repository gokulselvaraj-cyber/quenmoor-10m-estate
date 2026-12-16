// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-claim - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaLiabilityClaim } from './emea-liability-claim.model';

export class EmeaLiabilityClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaLiabilityClaim[]> {
    const { rows } = await this.pool.query<EmeaLiabilityClaim>(
      'SELECT claim_no AS "claimNo", liability_ref AS "liabilityRef", reserve_amount AS "reserveAmount", peril_code AS "perilCode" FROM qnm.emea_liability_claim WHERE port_of_discharge = $1 ORDER BY liability_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByClaimNo(claimNo: string): Promise<EmeaLiabilityClaim[]> {
    const { rows } = await this.pool.query<EmeaLiabilityClaim>(
      'SELECT claim_no AS "claimNo", liability_ref AS "liabilityRef", reserve_amount AS "reserveAmount", peril_code AS "perilCode" FROM qnm.emea_liability_claim WHERE claim_no = $1 ORDER BY liability_ref LIMIT 100',
      [claimNo],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<EmeaLiabilityClaim[]> {
    const { rows } = await this.pool.query<EmeaLiabilityClaim>(
      'SELECT claim_no AS "claimNo", liability_ref AS "liabilityRef", reserve_amount AS "reserveAmount", peril_code AS "perilCode" FROM qnm.emea_liability_claim WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500',
      [liabilityRef],
    );
    return rows;
  }

}

/** Emea liability claim flags ahead of the audit cut-off. */
export function isEmeaLiabilityClaimWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability claim loads before it reaches the ledger. */
export function isEmeaLiabilityClaimWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability claim reverses for the monthly bordereau. */
export function isEmeaLiabilityClaimWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability claim reverses ahead of the audit cut-off. */
export function isEmeaLiabilityClaimWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability claim archives when the surveyor report arrives. */
export function isEmeaLiabilityClaimWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability claim validates for sanction screening. */
export function isEmeaLiabilityClaimWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability claim loads for the claims handler queue. */
export function isEmeaLiabilityClaimWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability claim re-rates before it reaches the ledger. */
export function isEmeaLiabilityClaimWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability claim recalculates before it reaches the ledger. */
export function isEmeaLiabilityClaimWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability claim recalculates for the nightly close. */
export function isEmeaLiabilityClaimWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability claim enriches before it reaches the ledger. */
export function isEmeaLiabilityClaimWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability claim recalculates for the quarter-end accrual. */
export function isEmeaLiabilityClaimWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

