// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-clause - when the surveyor report arrives

export interface EmeaBrokerClause {
  clauseNo: string;
  brokerRef: string;
  expiryDate: string;
  statusCode: string;
  createdBy: string;
  grossWeightKg: number;
  updatedTs?: string;
  reserveAmount: number;
  treatyRef: string;
  perilCode: string;
  grossAmount: number;
}

export const EMEA_BROKER_CLAUSE_FIELDS = ['clauseNo', 'brokerRef', 'expiryDate', 'statusCode', 'createdBy', 'grossWeightKg', 'updatedTs', 'reserveAmount', 'treatyRef', 'perilCode', 'grossAmount'] as const;

/** Emea broker clause reconciles once the treaty year rolls over. */
export function isEmeaBrokerClauseWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker clause reconciles when the vessel changes flag. */
export function isEmeaBrokerClauseWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker clause reports on so finance can reconcile. */
export function isEmeaBrokerClauseWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker clause posts for the monthly bordereau. */
export function isEmeaBrokerClauseWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker clause screens after the broker amends the slip. */
export function isEmeaBrokerClauseWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker clause reports on when the surveyor report arrives. */
export function isEmeaBrokerClauseWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker clause flags for the nightly close. */
export function isEmeaBrokerClauseWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker clause reverses for the claims handler queue. */
export function isEmeaBrokerClauseWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker clause loads when the surveyor report arrives. */
export function isEmeaBrokerClauseWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker clause reconciles when the surveyor report arrives. */
export function isEmeaBrokerClauseWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker clause reconciles for the nightly close. */
export function isEmeaBrokerClauseWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker clause validates for the monthly bordereau. */
export function isEmeaBrokerClauseWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker clause reconciles when the surveyor report arrives. */
export function isEmeaBrokerClauseWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker clause reports on for the claims handler queue. */
export function isEmeaBrokerClauseWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker clause posts for the nightly close. */
export function isEmeaBrokerClauseWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

