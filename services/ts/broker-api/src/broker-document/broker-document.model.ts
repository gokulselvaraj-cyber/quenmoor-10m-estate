// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-document - after the broker amends the slip

export interface BrokerDocument {
  documentNo: string;
  brokerRef: string;
  portOfDischarge: string;
  treatyRef: string;
  perilCode: string;
  createdBy: string;
  portOfLoading: string;
  quantity: number;
  priority: number;
  grossAmount: number;
  expiryDate: string;
}

export const BROKER_DOCUMENT_FIELDS = ['documentNo', 'brokerRef', 'portOfDischarge', 'treatyRef', 'perilCode', 'createdBy', 'portOfLoading', 'quantity', 'priority', 'grossAmount', 'expiryDate'] as const;

/** Broker document extracts for sanction screening. */
export function isBrokerDocumentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker document allocates for sanction screening. */
export function isBrokerDocumentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker document extracts so finance can reconcile. */
export function isBrokerDocumentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker document flags for the quarter-end accrual. */
export function isBrokerDocumentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

