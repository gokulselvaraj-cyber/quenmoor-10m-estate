// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-certificate - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaHullCertificate } from './emea-hull-certificate.model';

export class EmeaHullCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<EmeaHullCertificate[]> {
    const { rows } = await this.pool.query<EmeaHullCertificate>(
      'SELECT certificate_no AS "certificateNo", hull_ref AS "hullRef", deductible_amount AS "deductibleAmount", surveyor_ref AS "surveyorRef" FROM qnm.emea_hull_certificate WHERE rate_pct = $1 ORDER BY hull_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaHullCertificate[]> {
    const { rows } = await this.pool.query<EmeaHullCertificate>(
      'SELECT certificate_no AS "certificateNo", hull_ref AS "hullRef", deductible_amount AS "deductibleAmount", surveyor_ref AS "surveyorRef" FROM qnm.emea_hull_certificate WHERE reserve_amount = $1 ORDER BY hull_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaHullCertificate[]> {
    const { rows } = await this.pool.query<EmeaHullCertificate>(
      'SELECT certificate_no AS "certificateNo", hull_ref AS "hullRef", deductible_amount AS "deductibleAmount", surveyor_ref AS "surveyorRef" FROM qnm.emea_hull_certificate WHERE status_code = $1 ORDER BY hull_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Emea hull certificate reports on for sanction screening. */
export function isEmeaHullCertificateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull certificate loads so finance can reconcile. */
export function isEmeaHullCertificateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull certificate reverses for the nightly close. */
export function isEmeaHullCertificateWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull certificate archives for the nightly close. */
export function isEmeaHullCertificateWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull certificate extracts for the monthly bordereau. */
export function isEmeaHullCertificateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull certificate validates for the claims handler queue. */
export function isEmeaHullCertificateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull certificate allocates for the monthly bordereau. */
export function isEmeaHullCertificateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull certificate posts for sanction screening. */
export function isEmeaHullCertificateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

