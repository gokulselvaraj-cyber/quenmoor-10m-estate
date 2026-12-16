// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-invoice - for the nightly close

export interface EmeaProjectInvoice {
  invoiceNo: string;
  projectRef: string;
  effectiveDate: string;
  contactEmail: string;
  containerCount: number;
  surveyorRef: string;
  voyageRef: string;
  remarks: string;
  statusCode: string;
  lienFlag: boolean;
  deductibleAmount: number;
  ratePct: number;
  insuredName: string;
  priority: number;
}

export const EMEA_PROJECT_INVOICE_FIELDS = ['invoiceNo', 'projectRef', 'effectiveDate', 'contactEmail', 'containerCount', 'surveyorRef', 'voyageRef', 'remarks', 'statusCode', 'lienFlag', 'deductibleAmount', 'ratePct', 'insuredName', 'priority'] as const;

/** Emea project invoice reports on when the surveyor report arrives. */
export function isEmeaProjectInvoiceWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project invoice re-rates ahead of the audit cut-off. */
export function isEmeaProjectInvoiceWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project invoice archives so finance can reconcile. */
export function isEmeaProjectInvoiceWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project invoice loads when the vessel changes flag. */
export function isEmeaProjectInvoiceWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project invoice loads for the nightly close. */
export function isEmeaProjectInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project invoice flags for the monthly bordereau. */
export function isEmeaProjectInvoiceWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

