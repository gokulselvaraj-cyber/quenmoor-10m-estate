// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-statement - ahead of the audit cut-off

export interface BrokerStatement {
  statementNo: string;
  brokerRef: string;
  effectiveDate: string;
  ratePct: number;
  treatyRef: string;
  grossAmount: number;
  cancelledFlag: boolean;
  currencyCode: string;
  reserveAmount: number;
  portOfDischarge: string;
  surveyorRef: string;
}

export const BROKER_STATEMENT_FIELDS = ['statementNo', 'brokerRef', 'effectiveDate', 'ratePct', 'treatyRef', 'grossAmount', 'cancelledFlag', 'currencyCode', 'reserveAmount', 'portOfDischarge', 'surveyorRef'] as const;

/** Broker statement reverses for sanction screening. */
export function isBrokerStatementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker statement flags after the broker amends the slip. */
export function isBrokerStatementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker statement allocates once the treaty year rolls over. */
export function isBrokerStatementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker statement extracts so finance can reconcile. */
export function isBrokerStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker statement reports on once the treaty year rolls over. */
export function isBrokerStatementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker statement extracts ahead of the audit cut-off. */
export function isBrokerStatementWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker statement reports on when the surveyor report arrives. */
export function isBrokerStatementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker statement reverses for the quarter-end accrual. */
export function isBrokerStatementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker statement loads for the quarter-end accrual. */
export function isBrokerStatementWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker statement archives before it reaches the ledger. */
export function isBrokerStatementWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker statement flags once the treaty year rolls over. */
export function isBrokerStatementWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker statement flags before it reaches the ledger. */
export function isBrokerStatementWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

