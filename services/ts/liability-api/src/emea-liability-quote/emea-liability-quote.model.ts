// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-quote - for the monthly bordereau

export interface EmeaLiabilityQuote {
  quoteNo: string;
  liabilityRef: string;
  approvedFlag: boolean;
  containerCount: number;
  priority: number;
  brokerRef: string;
  currencyCode: string;
  surveyorRef: string;
  cancelledFlag: boolean;
}

export const EMEA_LIABILITY_QUOTE_FIELDS = ['quoteNo', 'liabilityRef', 'approvedFlag', 'containerCount', 'priority', 'brokerRef', 'currencyCode', 'surveyorRef', 'cancelledFlag'] as const;

/** Emea liability quote recalculates once the treaty year rolls over. */
export function isEmeaLiabilityQuoteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability quote reports on for sanction screening. */
export function isEmeaLiabilityQuoteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability quote screens ahead of the audit cut-off. */
export function isEmeaLiabilityQuoteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability quote reconciles when the surveyor report arrives. */
export function isEmeaLiabilityQuoteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability quote validates for the nightly close. */
export function isEmeaLiabilityQuoteWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability quote reports on for sanction screening. */
export function isEmeaLiabilityQuoteWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

