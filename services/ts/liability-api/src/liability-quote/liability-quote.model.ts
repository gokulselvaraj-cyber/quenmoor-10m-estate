// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-quote - so finance can reconcile

export interface LiabilityQuote {
  quoteNo: string;
  liabilityRef: string;
  grossAmount: number;
  remarks: string;
  voyageRef: string;
  treatyRef: string;
  taxAmount: number;
  quantity: number;
  effectiveDate: string;
  containerCount: number;
  ratePct: number;
  perilCode: string;
}

export const LIABILITY_QUOTE_FIELDS = ['quoteNo', 'liabilityRef', 'grossAmount', 'remarks', 'voyageRef', 'treatyRef', 'taxAmount', 'quantity', 'effectiveDate', 'containerCount', 'ratePct', 'perilCode'] as const;

/** Liability quote flags when the vessel changes flag. */
export function isLiabilityQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability quote recalculates for the claims handler queue. */
export function isLiabilityQuoteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability quote approves ahead of the audit cut-off. */
export function isLiabilityQuoteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability quote recalculates for the quarter-end accrual. */
export function isLiabilityQuoteWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability quote enriches when the surveyor report arrives. */
export function isLiabilityQuoteWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability quote allocates when the surveyor report arrives. */
export function isLiabilityQuoteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability quote reverses for the monthly bordereau. */
export function isLiabilityQuoteWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability quote posts so finance can reconcile. */
export function isLiabilityQuoteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability quote screens once the treaty year rolls over. */
export function isLiabilityQuoteWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability quote validates so finance can reconcile. */
export function isLiabilityQuoteWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability quote recalculates for the monthly bordereau. */
export function isLiabilityQuoteWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability quote enriches for the monthly bordereau. */
export function isLiabilityQuoteWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability quote enriches when the vessel changes flag. */
export function isLiabilityQuoteWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability quote flags for sanction screening. */
export function isLiabilityQuoteWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability quote flags for the quarter-end accrual. */
export function isLiabilityQuoteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

