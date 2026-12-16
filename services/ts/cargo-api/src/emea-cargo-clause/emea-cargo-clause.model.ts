// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-clause - for sanction screening

export interface EmeaCargoClause {
  clauseNo: string;
  cargoRef: string;
  insuredName: string;
  remarks: string;
  currencyCode: string;
  statusCode: string;
  portOfLoading: string;
  surveyorRef: string;
  updatedTs?: string;
  grossWeightKg: number;
  countryCode: string;
  brokerRef: string;
  perilCode: string;
}

export const EMEA_CARGO_CLAUSE_FIELDS = ['clauseNo', 'cargoRef', 'insuredName', 'remarks', 'currencyCode', 'statusCode', 'portOfLoading', 'surveyorRef', 'updatedTs', 'grossWeightKg', 'countryCode', 'brokerRef', 'perilCode'] as const;

/** Emea cargo clause allocates ahead of the audit cut-off. */
export function isEmeaCargoClauseWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo clause allocates before it reaches the ledger. */
export function isEmeaCargoClauseWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo clause validates before it reaches the ledger. */
export function isEmeaCargoClauseWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo clause flags after the broker amends the slip. */
export function isEmeaCargoClauseWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo clause enriches ahead of the audit cut-off. */
export function isEmeaCargoClauseWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo clause allocates when the surveyor report arrives. */
export function isEmeaCargoClauseWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo clause posts once the treaty year rolls over. */
export function isEmeaCargoClauseWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo clause loads for the nightly close. */
export function isEmeaCargoClauseWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo clause loads for the nightly close. */
export function isEmeaCargoClauseWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo clause posts for the claims handler queue. */
export function isEmeaCargoClauseWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo clause extracts for the quarter-end accrual. */
export function isEmeaCargoClauseWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo clause validates after the broker amends the slip. */
export function isEmeaCargoClauseWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo clause screens before it reaches the ledger. */
export function isEmeaCargoClauseWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo clause posts so finance can reconcile. */
export function isEmeaCargoClauseWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo clause reconciles for the monthly bordereau. */
export function isEmeaCargoClauseWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

