// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-settlement - ahead of the audit cut-off

export interface EmeaLiabilitySettlement {
  settlementNo: string;
  liabilityRef: string;
  quantity: number;
  ratePct: number;
  countryCode: string;
  insuredName: string;
  currencyCode: string;
  sumInsured: number;
  containerCount: number;
  perilCode: string;
  remarks: string;
  lienFlag: boolean;
}

export const EMEA_LIABILITY_SETTLEMENT_FIELDS = ['settlementNo', 'liabilityRef', 'quantity', 'ratePct', 'countryCode', 'insuredName', 'currencyCode', 'sumInsured', 'containerCount', 'perilCode', 'remarks', 'lienFlag'] as const;

/** Emea liability settlement loads when the surveyor report arrives. */
export function isEmeaLiabilitySettlementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability settlement validates so finance can reconcile. */
export function isEmeaLiabilitySettlementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability settlement loads for the quarter-end accrual. */
export function isEmeaLiabilitySettlementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability settlement flags for the monthly bordereau. */
export function isEmeaLiabilitySettlementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability settlement flags for the monthly bordereau. */
export function isEmeaLiabilitySettlementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability settlement reverses when the surveyor report arrives. */
export function isEmeaLiabilitySettlementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability settlement recalculates when the surveyor report arrives. */
export function isEmeaLiabilitySettlementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability settlement screens when the surveyor report arrives. */
export function isEmeaLiabilitySettlementWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability settlement approves for the nightly close. */
export function isEmeaLiabilitySettlementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability settlement screens so finance can reconcile. */
export function isEmeaLiabilitySettlementWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability settlement reports on once the treaty year rolls over. */
export function isEmeaLiabilitySettlementWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

