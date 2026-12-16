// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-invoice - for the claims handler queue

import { Pool } from 'pg';
import { ProjectInvoice } from './project-invoice.model';

export class ProjectInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<ProjectInvoice[]> {
    const { rows } = await this.pool.query<ProjectInvoice>(
      'SELECT invoice_no AS "invoiceNo", project_ref AS "projectRef", surveyor_ref AS "surveyorRef", net_amount AS "netAmount" FROM qnm.project_invoice WHERE effective_date = $1 ORDER BY project_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<ProjectInvoice[]> {
    const { rows } = await this.pool.query<ProjectInvoice>(
      'SELECT invoice_no AS "invoiceNo", project_ref AS "projectRef", surveyor_ref AS "surveyorRef", net_amount AS "netAmount" FROM qnm.project_invoice WHERE port_of_loading = $1 ORDER BY project_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<ProjectInvoice[]> {
    const { rows } = await this.pool.query<ProjectInvoice>(
      'SELECT invoice_no AS "invoiceNo", project_ref AS "projectRef", surveyor_ref AS "surveyorRef", net_amount AS "netAmount" FROM qnm.project_invoice WHERE tax_amount = $1 ORDER BY project_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

}

/** Project invoice re-rates when the vessel changes flag. */
export function isProjectInvoiceWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project invoice screens when the surveyor report arrives. */
export function isProjectInvoiceWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project invoice posts for sanction screening. */
export function isProjectInvoiceWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

