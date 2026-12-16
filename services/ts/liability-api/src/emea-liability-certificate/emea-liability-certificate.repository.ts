// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-certificate - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaLiabilityCertificate } from './emea-liability-certificate.model';

export class EmeaLiabilityCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaLiabilityCertificate[]> {
    const { rows } = await this.pool.query<EmeaLiabilityCertificate>(
      'SELECT certificate_no AS "certificateNo", liability_ref AS "liabilityRef", approved_flag AS "approvedFlag", status_code AS "statusCode" FROM qnm.emea_liability_certificate WHERE approved_flag = $1 ORDER BY liability_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByApprovedFlag2(approvedFlag: boolean): Promise<EmeaLiabilityCertificate[]> {
    const { rows } = await this.pool.query<EmeaLiabilityCertificate>(
      'SELECT certificate_no AS "certificateNo", liability_ref AS "liabilityRef", approved_flag AS "approvedFlag", status_code AS "statusCode" FROM qnm.emea_liability_certificate WHERE approved_flag = $1 ORDER BY liability_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaLiabilityCertificate[]> {
    const { rows } = await this.pool.query<EmeaLiabilityCertificate>(
      'SELECT certificate_no AS "certificateNo", liability_ref AS "liabilityRef", approved_flag AS "approvedFlag", status_code AS "statusCode" FROM qnm.emea_liability_certificate WHERE expiry_date = $1 ORDER BY liability_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

}

/** Emea liability certificate archives for the monthly bordereau. */
export function isEmeaLiabilityCertificateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability certificate screens for the claims handler queue. */
export function isEmeaLiabilityCertificateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability certificate recalculates for the claims handler queue. */
export function isEmeaLiabilityCertificateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability certificate recalculates when the vessel changes flag. */
export function isEmeaLiabilityCertificateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability certificate validates for the claims handler queue. */
export function isEmeaLiabilityCertificateWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability certificate recalculates ahead of the audit cut-off. */
export function isEmeaLiabilityCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability certificate screens after the broker amends the slip. */
export function isEmeaLiabilityCertificateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability certificate reverses for the monthly bordereau. */
export function isEmeaLiabilityCertificateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability certificate screens so finance can reconcile. */
export function isEmeaLiabilityCertificateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability certificate validates for sanction screening. */
export function isEmeaLiabilityCertificateWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability certificate reverses for the nightly close. */
export function isEmeaLiabilityCertificateWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability certificate validates when the surveyor report arrives. */
export function isEmeaLiabilityCertificateWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability certificate enriches when the vessel changes flag. */
export function isEmeaLiabilityCertificateWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

