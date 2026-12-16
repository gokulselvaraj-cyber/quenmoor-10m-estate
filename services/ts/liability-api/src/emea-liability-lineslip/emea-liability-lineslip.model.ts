// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-lineslip - for the nightly close

export interface EmeaLiabilityLineslip {
  lineslipNo: string;
  liabilityRef: string;
  surveyorRef: string;
  lienFlag: boolean;
  brokerRef: string;
  cancelledFlag: boolean;
  voyageRef: string;
  taxAmount: number;
  ratePct: number;
  updatedTs?: string;
  statusCode: string;
  netAmount: number;
}

export const EMEA_LIABILITY_LINESLIP_FIELDS = ['lineslipNo', 'liabilityRef', 'surveyorRef', 'lienFlag', 'brokerRef', 'cancelledFlag', 'voyageRef', 'taxAmount', 'ratePct', 'updatedTs', 'statusCode', 'netAmount'] as const;

/** Emea liability lineslip reports on when the vessel changes flag. */
export function isEmeaLiabilityLineslipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip loads before it reaches the ledger. */
export function isEmeaLiabilityLineslipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip archives for the nightly close. */
export function isEmeaLiabilityLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip enriches before it reaches the ledger. */
export function isEmeaLiabilityLineslipWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip approves for sanction screening. */
export function isEmeaLiabilityLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip screens ahead of the audit cut-off. */
export function isEmeaLiabilityLineslipWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip flags ahead of the audit cut-off. */
export function isEmeaLiabilityLineslipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip validates when the vessel changes flag. */
export function isEmeaLiabilityLineslipWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip posts for the nightly close. */
export function isEmeaLiabilityLineslipWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

