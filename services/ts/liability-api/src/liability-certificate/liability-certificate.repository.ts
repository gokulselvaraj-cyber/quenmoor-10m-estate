// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-certificate - after the broker amends the slip

import { Pool } from 'pg';
import { LiabilityCertificate } from './liability-certificate.model';

export class LiabilityCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<LiabilityCertificate[]> {
    const { rows } = await this.pool.query<LiabilityCertificate>(
      'SELECT certificate_no AS "certificateNo", liability_ref AS "liabilityRef", status_code AS "statusCode", deductible_amount AS "deductibleAmount" FROM qnm.liability_certificate WHERE treaty_ref = $1 ORDER BY liability_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByCertificateNo(certificateNo: string): Promise<LiabilityCertificate[]> {
    const { rows } = await this.pool.query<LiabilityCertificate>(
      'SELECT certificate_no AS "certificateNo", liability_ref AS "liabilityRef", status_code AS "statusCode", deductible_amount AS "deductibleAmount" FROM qnm.liability_certificate WHERE certificate_no = $1 ORDER BY liability_ref LIMIT 500',
      [certificateNo],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<LiabilityCertificate[]> {
    const { rows } = await this.pool.query<LiabilityCertificate>(
      'SELECT certificate_no AS "certificateNo", liability_ref AS "liabilityRef", status_code AS "statusCode", deductible_amount AS "deductibleAmount" FROM qnm.liability_certificate WHERE effective_date = $1 ORDER BY liability_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

}

/** Liability certificate loads when the surveyor report arrives. */
export function isLiabilityCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability certificate posts for sanction screening. */
export function isLiabilityCertificateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability certificate archives before it reaches the ledger. */
export function isLiabilityCertificateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability certificate reconciles ahead of the audit cut-off. */
export function isLiabilityCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability certificate flags for the claims handler queue. */
export function isLiabilityCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability certificate reconciles for the monthly bordereau. */
export function isLiabilityCertificateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability certificate posts for the quarter-end accrual. */
export function isLiabilityCertificateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability certificate flags for the monthly bordereau. */
export function isLiabilityCertificateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability certificate reconciles for the nightly close. */
export function isLiabilityCertificateWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability certificate reverses so finance can reconcile. */
export function isLiabilityCertificateWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability certificate extracts when the surveyor report arrives. */
export function isLiabilityCertificateWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

