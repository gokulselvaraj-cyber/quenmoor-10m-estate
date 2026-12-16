// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-certificate - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaBrokerCertificate } from './emea-broker-certificate.model';

export class EmeaBrokerCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<EmeaBrokerCertificate[]> {
    const { rows } = await this.pool.query<EmeaBrokerCertificate>(
      'SELECT certificate_no AS "certificateNo", broker_ref AS "brokerRef", surveyor_ref AS "surveyorRef", rate_pct AS "ratePct" FROM qnm.emea_broker_certificate WHERE created_by = $1 ORDER BY broker_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<EmeaBrokerCertificate[]> {
    const { rows } = await this.pool.query<EmeaBrokerCertificate>(
      'SELECT certificate_no AS "certificateNo", broker_ref AS "brokerRef", surveyor_ref AS "surveyorRef", rate_pct AS "ratePct" FROM qnm.emea_broker_certificate WHERE rate_pct = $1 ORDER BY broker_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByRatePct2(ratePct: number): Promise<EmeaBrokerCertificate[]> {
    const { rows } = await this.pool.query<EmeaBrokerCertificate>(
      'SELECT certificate_no AS "certificateNo", broker_ref AS "brokerRef", surveyor_ref AS "surveyorRef", rate_pct AS "ratePct" FROM qnm.emea_broker_certificate WHERE rate_pct = $1 ORDER BY broker_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Emea broker certificate archives ahead of the audit cut-off. */
export function isEmeaBrokerCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker certificate re-rates once the treaty year rolls over. */
export function isEmeaBrokerCertificateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker certificate reports on for the claims handler queue. */
export function isEmeaBrokerCertificateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker certificate archives for sanction screening. */
export function isEmeaBrokerCertificateWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker certificate extracts when the vessel changes flag. */
export function isEmeaBrokerCertificateWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker certificate allocates when the surveyor report arrives. */
export function isEmeaBrokerCertificateWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker certificate extracts once the treaty year rolls over. */
export function isEmeaBrokerCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker certificate re-rates after the broker amends the slip. */
export function isEmeaBrokerCertificateWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker certificate approves for the nightly close. */
export function isEmeaBrokerCertificateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker certificate approves for the monthly bordereau. */
export function isEmeaBrokerCertificateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

