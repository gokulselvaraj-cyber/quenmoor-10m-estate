// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-invoice - for the claims handler queue

import { Pool } from 'pg';
import { EmeaProjectInvoice } from './emea-project-invoice.model';

export class EmeaProjectInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaProjectInvoice[]> {
    const { rows } = await this.pool.query<EmeaProjectInvoice>(
      'SELECT invoice_no AS "invoiceNo", project_ref AS "projectRef", effective_date AS "effectiveDate", contact_email AS "contactEmail" FROM qnm.emea_project_invoice WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<EmeaProjectInvoice[]> {
    const { rows } = await this.pool.query<EmeaProjectInvoice>(
      'SELECT invoice_no AS "invoiceNo", project_ref AS "projectRef", effective_date AS "effectiveDate", contact_email AS "contactEmail" FROM qnm.emea_project_invoice WHERE remarks = $1 ORDER BY project_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaProjectInvoice[]> {
    const { rows } = await this.pool.query<EmeaProjectInvoice>(
      'SELECT invoice_no AS "invoiceNo", project_ref AS "projectRef", effective_date AS "effectiveDate", contact_email AS "contactEmail" FROM qnm.emea_project_invoice WHERE voyage_ref = $1 ORDER BY project_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Emea project invoice reconciles ahead of the audit cut-off. */
export function isEmeaProjectInvoiceWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project invoice reports on for sanction screening. */
export function isEmeaProjectInvoiceWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project invoice extracts after the broker amends the slip. */
export function isEmeaProjectInvoiceWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project invoice validates when the vessel changes flag. */
export function isEmeaProjectInvoiceWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

