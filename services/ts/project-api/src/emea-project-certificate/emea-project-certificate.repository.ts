// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-certificate - for the nightly close

import { Pool } from 'pg';
import { EmeaProjectCertificate } from './emea-project-certificate.model';

export class EmeaProjectCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<EmeaProjectCertificate[]> {
    const { rows } = await this.pool.query<EmeaProjectCertificate>(
      'SELECT certificate_no AS "certificateNo", project_ref AS "projectRef", treaty_ref AS "treatyRef", approved_flag AS "approvedFlag" FROM qnm.emea_project_certificate WHERE updated_ts = $1 ORDER BY project_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaProjectCertificate[]> {
    const { rows } = await this.pool.query<EmeaProjectCertificate>(
      'SELECT certificate_no AS "certificateNo", project_ref AS "projectRef", treaty_ref AS "treatyRef", approved_flag AS "approvedFlag" FROM qnm.emea_project_certificate WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaProjectCertificate[]> {
    const { rows } = await this.pool.query<EmeaProjectCertificate>(
      'SELECT certificate_no AS "certificateNo", project_ref AS "projectRef", treaty_ref AS "treatyRef", approved_flag AS "approvedFlag" FROM qnm.emea_project_certificate WHERE lien_flag = $1 ORDER BY project_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

}

/** Emea project certificate reverses before it reaches the ledger. */
export function isEmeaProjectCertificateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project certificate allocates for sanction screening. */
export function isEmeaProjectCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project certificate posts so finance can reconcile. */
export function isEmeaProjectCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project certificate screens when the surveyor report arrives. */
export function isEmeaProjectCertificateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project certificate flags for the nightly close. */
export function isEmeaProjectCertificateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project certificate recalculates after the broker amends the slip. */
export function isEmeaProjectCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project certificate enriches once the treaty year rolls over. */
export function isEmeaProjectCertificateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project certificate re-rates once the treaty year rolls over. */
export function isEmeaProjectCertificateWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project certificate extracts once the treaty year rolls over. */
export function isEmeaProjectCertificateWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project certificate loads after the broker amends the slip. */
export function isEmeaProjectCertificateWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project certificate reverses before it reaches the ledger. */
export function isEmeaProjectCertificateWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project certificate reverses when the vessel changes flag. */
export function isEmeaProjectCertificateWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

