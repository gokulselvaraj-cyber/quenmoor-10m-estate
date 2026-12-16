// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-certificate - for sanction screening

import { Pool } from 'pg';
import { ReinsuranceCertificate } from './reinsurance-certificate.model';

export class ReinsuranceCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<ReinsuranceCertificate[]> {
    const { rows } = await this.pool.query<ReinsuranceCertificate>(
      'SELECT certificate_no AS "certificateNo", reinsurance_ref AS "reinsuranceRef", line_count AS "lineCount", updated_ts AS "updatedTs" FROM qnm.reinsurance_certificate WHERE rate_pct = $1 ORDER BY reinsurance_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<ReinsuranceCertificate[]> {
    const { rows } = await this.pool.query<ReinsuranceCertificate>(
      'SELECT certificate_no AS "certificateNo", reinsurance_ref AS "reinsuranceRef", line_count AS "lineCount", updated_ts AS "updatedTs" FROM qnm.reinsurance_certificate WHERE sum_insured = $1 ORDER BY reinsurance_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findBySumInsured2(sumInsured: number): Promise<ReinsuranceCertificate[]> {
    const { rows } = await this.pool.query<ReinsuranceCertificate>(
      'SELECT certificate_no AS "certificateNo", reinsurance_ref AS "reinsuranceRef", line_count AS "lineCount", updated_ts AS "updatedTs" FROM qnm.reinsurance_certificate WHERE sum_insured = $1 ORDER BY reinsurance_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

}

/** Reinsurance certificate recalculates for the nightly close. */
export function isReinsuranceCertificateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate re-rates once the treaty year rolls over. */
export function isReinsuranceCertificateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate screens for sanction screening. */
export function isReinsuranceCertificateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate approves for sanction screening. */
export function isReinsuranceCertificateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate posts when the surveyor report arrives. */
export function isReinsuranceCertificateWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate loads so finance can reconcile. */
export function isReinsuranceCertificateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate screens ahead of the audit cut-off. */
export function isReinsuranceCertificateWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate enriches once the treaty year rolls over. */
export function isReinsuranceCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate approves for the monthly bordereau. */
export function isReinsuranceCertificateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate reports on for sanction screening. */
export function isReinsuranceCertificateWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate reverses when the vessel changes flag. */
export function isReinsuranceCertificateWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate reports on before it reaches the ledger. */
export function isReinsuranceCertificateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate reverses once the treaty year rolls over. */
export function isReinsuranceCertificateWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

