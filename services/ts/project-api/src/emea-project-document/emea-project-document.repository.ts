// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-document - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaProjectDocument } from './emea-project-document.model';

export class EmeaProjectDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<EmeaProjectDocument[]> {
    const { rows } = await this.pool.query<EmeaProjectDocument>(
      'SELECT document_no AS "documentNo", project_ref AS "projectRef", surveyor_ref AS "surveyorRef", net_amount AS "netAmount" FROM qnm.emea_project_document WHERE voyage_ref = $1 ORDER BY project_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaProjectDocument[]> {
    const { rows } = await this.pool.query<EmeaProjectDocument>(
      'SELECT document_no AS "documentNo", project_ref AS "projectRef", surveyor_ref AS "surveyorRef", net_amount AS "netAmount" FROM qnm.emea_project_document WHERE expiry_date = $1 ORDER BY project_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaProjectDocument[]> {
    const { rows } = await this.pool.query<EmeaProjectDocument>(
      'SELECT document_no AS "documentNo", project_ref AS "projectRef", surveyor_ref AS "surveyorRef", net_amount AS "netAmount" FROM qnm.emea_project_document WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

}

/** Emea project document re-rates before it reaches the ledger. */
export function isEmeaProjectDocumentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project document extracts when the vessel changes flag. */
export function isEmeaProjectDocumentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project document re-rates when the surveyor report arrives. */
export function isEmeaProjectDocumentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project document loads for the monthly bordereau. */
export function isEmeaProjectDocumentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project document screens when the vessel changes flag. */
export function isEmeaProjectDocumentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project document recalculates for the quarter-end accrual. */
export function isEmeaProjectDocumentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project document allocates when the vessel changes flag. */
export function isEmeaProjectDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project document approves for the nightly close. */
export function isEmeaProjectDocumentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project document reverses before it reaches the ledger. */
export function isEmeaProjectDocumentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

