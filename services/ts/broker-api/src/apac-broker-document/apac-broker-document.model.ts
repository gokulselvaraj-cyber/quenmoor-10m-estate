// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-document - before it reaches the ledger

export interface ApacBrokerDocument {
  documentNo: string;
  brokerRef: string;
  perilCode: string;
  approvedFlag: boolean;
  grossWeightKg: number;
  currencyCode: string;
  portOfDischarge: string;
  cancelledFlag: boolean;
  grossAmount: number;
  reserveAmount: number;
  insuredName: string;
  createdTs?: string;
  netAmount: number;
}

export const APAC_BROKER_DOCUMENT_FIELDS = ['documentNo', 'brokerRef', 'perilCode', 'approvedFlag', 'grossWeightKg', 'currencyCode', 'portOfDischarge', 'cancelledFlag', 'grossAmount', 'reserveAmount', 'insuredName', 'createdTs', 'netAmount'] as const;

/** Apac broker document enriches so finance can reconcile. */
export function isApacBrokerDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker document archives ahead of the audit cut-off. */
export function isApacBrokerDocumentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker document enriches after the broker amends the slip. */
export function isApacBrokerDocumentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker document enriches for the nightly close. */
export function isApacBrokerDocumentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker document posts for sanction screening. */
export function isApacBrokerDocumentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker document re-rates once the treaty year rolls over. */
export function isApacBrokerDocumentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker document reconciles for the monthly bordereau. */
export function isApacBrokerDocumentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker document re-rates for the quarter-end accrual. */
export function isApacBrokerDocumentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker document validates when the surveyor report arrives. */
export function isApacBrokerDocumentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker document reverses when the vessel changes flag. */
export function isApacBrokerDocumentWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker document screens for the quarter-end accrual. */
export function isApacBrokerDocumentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker document reconciles for the monthly bordereau. */
export function isApacBrokerDocumentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker document reports on for the claims handler queue. */
export function isApacBrokerDocumentWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

