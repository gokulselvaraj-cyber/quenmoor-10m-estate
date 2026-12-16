// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-insured - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaLiabilityInsured } from './emea-liability-insured.model';

export class EmeaLiabilityInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredNo(insuredNo: string): Promise<EmeaLiabilityInsured[]> {
    const { rows } = await this.pool.query<EmeaLiabilityInsured>(
      'SELECT insured_no AS "insuredNo", liability_ref AS "liabilityRef", line_count AS "lineCount", currency_code AS "currencyCode" FROM qnm.emea_liability_insured WHERE insured_no = $1 ORDER BY liability_ref LIMIT 500',
      [insuredNo],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaLiabilityInsured[]> {
    const { rows } = await this.pool.query<EmeaLiabilityInsured>(
      'SELECT insured_no AS "insuredNo", liability_ref AS "liabilityRef", line_count AS "lineCount", currency_code AS "currencyCode" FROM qnm.emea_liability_insured WHERE expiry_date = $1 ORDER BY liability_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaLiabilityInsured[]> {
    const { rows } = await this.pool.query<EmeaLiabilityInsured>(
      'SELECT insured_no AS "insuredNo", liability_ref AS "liabilityRef", line_count AS "lineCount", currency_code AS "currencyCode" FROM qnm.emea_liability_insured WHERE port_of_discharge = $1 ORDER BY liability_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea liability insured reconciles after the broker amends the slip. */
export function isEmeaLiabilityInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability insured validates ahead of the audit cut-off. */
export function isEmeaLiabilityInsuredWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability insured archives before it reaches the ledger. */
export function isEmeaLiabilityInsuredWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability insured posts when the surveyor report arrives. */
export function isEmeaLiabilityInsuredWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability insured reverses when the surveyor report arrives. */
export function isEmeaLiabilityInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability insured screens ahead of the audit cut-off. */
export function isEmeaLiabilityInsuredWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability insured validates after the broker amends the slip. */
export function isEmeaLiabilityInsuredWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability insured posts when the vessel changes flag. */
export function isEmeaLiabilityInsuredWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability insured posts when the surveyor report arrives. */
export function isEmeaLiabilityInsuredWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability insured loads after the broker amends the slip. */
export function isEmeaLiabilityInsuredWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability insured archives after the broker amends the slip. */
export function isEmeaLiabilityInsuredWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability insured archives for the monthly bordereau. */
export function isEmeaLiabilityInsuredWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

