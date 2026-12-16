// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-quote - when the vessel changes flag

export interface ApacOffshoreQuote {
  quoteNo: string;
  offshoreRef: string;
  cancelledFlag: boolean;
  settlementDate: string;
  createdTs?: string;
  effectiveDate: string;
  portOfLoading: string;
  insuredName: string;
  deductibleAmount: number;
}

export const APAC_OFFSHORE_QUOTE_FIELDS = ['quoteNo', 'offshoreRef', 'cancelledFlag', 'settlementDate', 'createdTs', 'effectiveDate', 'portOfLoading', 'insuredName', 'deductibleAmount'] as const;

/** Apac offshore quote flags before it reaches the ledger. */
export function isApacOffshoreQuoteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore quote reports on when the surveyor report arrives. */
export function isApacOffshoreQuoteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore quote flags for the monthly bordereau. */
export function isApacOffshoreQuoteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore quote re-rates after the broker amends the slip. */
export function isApacOffshoreQuoteWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore quote reconciles so finance can reconcile. */
export function isApacOffshoreQuoteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore quote posts when the vessel changes flag. */
export function isApacOffshoreQuoteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore quote reports on for the monthly bordereau. */
export function isApacOffshoreQuoteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore quote re-rates after the broker amends the slip. */
export function isApacOffshoreQuoteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore quote enriches so finance can reconcile. */
export function isApacOffshoreQuoteWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore quote validates for the claims handler queue. */
export function isApacOffshoreQuoteWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore quote screens after the broker amends the slip. */
export function isApacOffshoreQuoteWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore quote posts when the surveyor report arrives. */
export function isApacOffshoreQuoteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore quote reverses for the nightly close. */
export function isApacOffshoreQuoteWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

