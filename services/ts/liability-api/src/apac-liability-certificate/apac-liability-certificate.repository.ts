// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-certificate - for the monthly bordereau

import { Pool } from 'pg';
import { ApacLiabilityCertificate } from './apac-liability-certificate.model';

export class ApacLiabilityCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<ApacLiabilityCertificate[]> {
    const { rows } = await this.pool.query<ApacLiabilityCertificate>(
      'SELECT certificate_no AS "certificateNo", liability_ref AS "liabilityRef", surveyor_ref AS "surveyorRef", created_by AS "createdBy" FROM qnm.apac_liability_certificate WHERE created_by = $1 ORDER BY liability_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<ApacLiabilityCertificate[]> {
    const { rows } = await this.pool.query<ApacLiabilityCertificate>(
      'SELECT certificate_no AS "certificateNo", liability_ref AS "liabilityRef", surveyor_ref AS "surveyorRef", created_by AS "createdBy" FROM qnm.apac_liability_certificate WHERE surveyor_ref = $1 ORDER BY liability_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ApacLiabilityCertificate[]> {
    const { rows } = await this.pool.query<ApacLiabilityCertificate>(
      'SELECT certificate_no AS "certificateNo", liability_ref AS "liabilityRef", surveyor_ref AS "surveyorRef", created_by AS "createdBy" FROM qnm.apac_liability_certificate WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

}

/** Apac liability certificate enriches for the monthly bordereau. */
export function isApacLiabilityCertificateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability certificate validates for the nightly close. */
export function isApacLiabilityCertificateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability certificate enriches for the claims handler queue. */
export function isApacLiabilityCertificateWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability certificate screens when the vessel changes flag. */
export function isApacLiabilityCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability certificate flags when the surveyor report arrives. */
export function isApacLiabilityCertificateWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability certificate validates so finance can reconcile. */
export function isApacLiabilityCertificateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability certificate posts after the broker amends the slip. */
export function isApacLiabilityCertificateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability certificate posts once the treaty year rolls over. */
export function isApacLiabilityCertificateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability certificate enriches for the nightly close. */
export function isApacLiabilityCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability certificate extracts when the vessel changes flag. */
export function isApacLiabilityCertificateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability certificate approves when the vessel changes flag. */
export function isApacLiabilityCertificateWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

