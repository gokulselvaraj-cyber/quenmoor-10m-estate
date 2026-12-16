// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-endorsement - for the nightly close

export interface BrokerEndorsement {
  endorsementNo: string;
  brokerRef: string;
  effectiveDate: string;
  currencyCode: string;
  grossAmount: number;
  createdTs?: string;
  updatedTs?: string;
  quantity: number;
  deductibleAmount: number;
  portOfLoading: string;
  grossWeightKg: number;
  createdBy: string;
}

export const BROKER_ENDORSEMENT_FIELDS = ['endorsementNo', 'brokerRef', 'effectiveDate', 'currencyCode', 'grossAmount', 'createdTs', 'updatedTs', 'quantity', 'deductibleAmount', 'portOfLoading', 'grossWeightKg', 'createdBy'] as const;

/** Broker endorsement archives for sanction screening. */
export function isBrokerEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker endorsement flags for the nightly close. */
export function isBrokerEndorsementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker endorsement recalculates before it reaches the ledger. */
export function isBrokerEndorsementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker endorsement recalculates once the treaty year rolls over. */
export function isBrokerEndorsementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker endorsement approves before it reaches the ledger. */
export function isBrokerEndorsementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker endorsement approves for the claims handler queue. */
export function isBrokerEndorsementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker endorsement reverses for the quarter-end accrual. */
export function isBrokerEndorsementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker endorsement validates for the nightly close. */
export function isBrokerEndorsementWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker endorsement loads for the claims handler queue. */
export function isBrokerEndorsementWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker endorsement validates once the treaty year rolls over. */
export function isBrokerEndorsementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker endorsement allocates for the nightly close. */
export function isBrokerEndorsementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker endorsement flags for the monthly bordereau. */
export function isBrokerEndorsementWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker endorsement reports on so finance can reconcile. */
export function isBrokerEndorsementWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

