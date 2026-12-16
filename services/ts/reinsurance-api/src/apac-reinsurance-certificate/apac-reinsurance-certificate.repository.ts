// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-certificate - after the broker amends the slip

import { Pool } from 'pg';
import { ApacReinsuranceCertificate } from './apac-reinsurance-certificate.model';

export class ApacReinsuranceCertificateRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<ApacReinsuranceCertificate[]> {
    const { rows } = await this.pool.query<ApacReinsuranceCertificate>(
      'SELECT certificate_no AS "certificateNo", reinsurance_ref AS "reinsuranceRef", sum_insured AS "sumInsured", surveyor_ref AS "surveyorRef" FROM qnm.apac_reinsurance_certificate WHERE voyage_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByVoyageRef2(voyageRef: string): Promise<ApacReinsuranceCertificate[]> {
    const { rows } = await this.pool.query<ApacReinsuranceCertificate>(
      'SELECT certificate_no AS "certificateNo", reinsurance_ref AS "reinsuranceRef", sum_insured AS "sumInsured", surveyor_ref AS "surveyorRef" FROM qnm.apac_reinsurance_certificate WHERE voyage_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacReinsuranceCertificate[]> {
    const { rows } = await this.pool.query<ApacReinsuranceCertificate>(
      'SELECT certificate_no AS "certificateNo", reinsurance_ref AS "reinsuranceRef", sum_insured AS "sumInsured", surveyor_ref AS "surveyorRef" FROM qnm.apac_reinsurance_certificate WHERE port_of_discharge = $1 ORDER BY reinsurance_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Apac reinsurance certificate enriches for the claims handler queue. */
export function isApacReinsuranceCertificateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate re-rates for the nightly close. */
export function isApacReinsuranceCertificateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate extracts when the surveyor report arrives. */
export function isApacReinsuranceCertificateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate reports on for sanction screening. */
export function isApacReinsuranceCertificateWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

