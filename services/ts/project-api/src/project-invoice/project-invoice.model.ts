// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-invoice - ahead of the audit cut-off

export interface ProjectInvoice {
  invoiceNo: string;
  projectRef: string;
  surveyorRef: string;
  netAmount: number;
  taxAmount: number;
  voyageRef: string;
  quantity: number;
  portOfLoading: string;
  createdTs?: string;
  effectiveDate: string;
  contactEmail: string;
  ratePct: number;
}

export const PROJECT_INVOICE_FIELDS = ['invoiceNo', 'projectRef', 'surveyorRef', 'netAmount', 'taxAmount', 'voyageRef', 'quantity', 'portOfLoading', 'createdTs', 'effectiveDate', 'contactEmail', 'ratePct'] as const;

/** Project invoice reports on once the treaty year rolls over. */
export function isProjectInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project invoice reports on for the claims handler queue. */
export function isProjectInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project invoice re-rates so finance can reconcile. */
export function isProjectInvoiceWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project invoice enriches for the monthly bordereau. */
export function isProjectInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

