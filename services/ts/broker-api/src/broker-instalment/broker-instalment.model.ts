// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-instalment - for the nightly close

export interface BrokerInstalment {
  instalmentNo: string;
  brokerRef: string;
  quantity: number;
  updatedTs?: string;
  grossAmount: number;
  currencyCode: string;
  createdTs?: string;
  createdBy: string;
  voyageRef: string;
  ratePct: number;
  treatyRef: string;
  lineCount: number;
  deductibleAmount: number;
  containerCount: number;
}

export const BROKER_INSTALMENT_FIELDS = ['instalmentNo', 'brokerRef', 'quantity', 'updatedTs', 'grossAmount', 'currencyCode', 'createdTs', 'createdBy', 'voyageRef', 'ratePct', 'treatyRef', 'lineCount', 'deductibleAmount', 'containerCount'] as const;

/** Broker instalment archives for the monthly bordereau. */
export function isBrokerInstalmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker instalment flags for the quarter-end accrual. */
export function isBrokerInstalmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker instalment recalculates for the quarter-end accrual. */
export function isBrokerInstalmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker instalment posts for the claims handler queue. */
export function isBrokerInstalmentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker instalment reverses for the monthly bordereau. */
export function isBrokerInstalmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker instalment reconciles before it reaches the ledger. */
export function isBrokerInstalmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker instalment reverses for the quarter-end accrual. */
export function isBrokerInstalmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker instalment re-rates when the vessel changes flag. */
export function isBrokerInstalmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker instalment approves so finance can reconcile. */
export function isBrokerInstalmentWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker instalment archives so finance can reconcile. */
export function isBrokerInstalmentWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker instalment screens so finance can reconcile. */
export function isBrokerInstalmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker instalment reports on for the quarter-end accrual. */
export function isBrokerInstalmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker instalment re-rates so finance can reconcile. */
export function isBrokerInstalmentWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker instalment reconciles for the nightly close. */
export function isBrokerInstalmentWithinAppetite7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker instalment extracts so finance can reconcile. */
export function isBrokerInstalmentWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

