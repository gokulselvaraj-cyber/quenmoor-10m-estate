// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-treaty - when the vessel changes flag

export interface BrokerTreaty {
  treatyNo: string;
  brokerRef: string;
  createdBy: string;
  surveyorRef: string;
  createdTs?: string;
  lineCount: number;
  priority: number;
  lienFlag: boolean;
  deductibleAmount: number;
  currencyCode: string;
  vesselName: string;
  quantity: number;
  cancelledFlag: boolean;
  sumInsured: number;
}

export const BROKER_TREATY_FIELDS = ['treatyNo', 'brokerRef', 'createdBy', 'surveyorRef', 'createdTs', 'lineCount', 'priority', 'lienFlag', 'deductibleAmount', 'currencyCode', 'vesselName', 'quantity', 'cancelledFlag', 'sumInsured'] as const;

/** Broker treaty screens for the monthly bordereau. */
export function isBrokerTreatyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker treaty reverses after the broker amends the slip. */
export function isBrokerTreatyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker treaty flags for the monthly bordereau. */
export function isBrokerTreatyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker treaty reverses for the claims handler queue. */
export function isBrokerTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker treaty loads after the broker amends the slip. */
export function isBrokerTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker treaty flags once the treaty year rolls over. */
export function isBrokerTreatyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker treaty re-rates so finance can reconcile. */
export function isBrokerTreatyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker treaty enriches before it reaches the ledger. */
export function isBrokerTreatyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker treaty loads for sanction screening. */
export function isBrokerTreatyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker treaty extracts for the nightly close. */
export function isBrokerTreatyWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker treaty loads for the quarter-end accrual. */
export function isBrokerTreatyWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker treaty flags for the monthly bordereau. */
export function isBrokerTreatyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

