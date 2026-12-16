// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-quote - once the treaty year rolls over

export interface ProjectQuote {
  quoteNo: string;
  projectRef: string;
  taxAmount: number;
  vesselName: string;
  cargoClass: string;
  createdBy: string;
  priority: number;
  currencyCode: string;
  remarks: string;
  sumInsured: number;
  quantity: number;
}

export const PROJECT_QUOTE_FIELDS = ['quoteNo', 'projectRef', 'taxAmount', 'vesselName', 'cargoClass', 'createdBy', 'priority', 'currencyCode', 'remarks', 'sumInsured', 'quantity'] as const;

/** Project quote allocates when the surveyor report arrives. */
export function isProjectQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project quote loads after the broker amends the slip. */
export function isProjectQuoteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project quote recalculates for the nightly close. */
export function isProjectQuoteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project quote reports on for the quarter-end accrual. */
export function isProjectQuoteWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project quote enriches when the vessel changes flag. */
export function isProjectQuoteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

