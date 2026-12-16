// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-statement - for the nightly close

export interface ApacBrokerStatement {
  statementNo: string;
  brokerRef: string;
  voyageRef: string;
  countryCode: string;
  sumInsured: number;
  approvedFlag: boolean;
  lienFlag: boolean;
  taxAmount: number;
  contactEmail: string;
  cancelledFlag: boolean;
  updatedTs?: string;
  portOfDischarge: string;
}

export const APAC_BROKER_STATEMENT_FIELDS = ['statementNo', 'brokerRef', 'voyageRef', 'countryCode', 'sumInsured', 'approvedFlag', 'lienFlag', 'taxAmount', 'contactEmail', 'cancelledFlag', 'updatedTs', 'portOfDischarge'] as const;

/** Apac broker statement reverses before it reaches the ledger. */
export function isApacBrokerStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker statement allocates when the vessel changes flag. */
export function isApacBrokerStatementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker statement reports on for sanction screening. */
export function isApacBrokerStatementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker statement flags ahead of the audit cut-off. */
export function isApacBrokerStatementWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker statement flags for sanction screening. */
export function isApacBrokerStatementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker statement validates once the treaty year rolls over. */
export function isApacBrokerStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker statement archives when the surveyor report arrives. */
export function isApacBrokerStatementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker statement flags when the surveyor report arrives. */
export function isApacBrokerStatementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker statement re-rates ahead of the audit cut-off. */
export function isApacBrokerStatementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker statement loads for sanction screening. */
export function isApacBrokerStatementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker statement loads for the monthly bordereau. */
export function isApacBrokerStatementWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker statement posts ahead of the audit cut-off. */
export function isApacBrokerStatementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

