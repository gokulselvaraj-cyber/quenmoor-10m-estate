// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-renewal - ahead of the audit cut-off

export interface EmeaOffshoreRenewal {
  renewalNo: string;
  offshoreRef: string;
  surveyorRef: string;
  treatyRef: string;
  effectiveDate: string;
  insuredName: string;
  remarks: string;
  settlementDate: string;
  approvedFlag: boolean;
  reserveAmount: number;
  brokerRef: string;
  lineCount: number;
}

export const EMEA_OFFSHORE_RENEWAL_FIELDS = ['renewalNo', 'offshoreRef', 'surveyorRef', 'treatyRef', 'effectiveDate', 'insuredName', 'remarks', 'settlementDate', 'approvedFlag', 'reserveAmount', 'brokerRef', 'lineCount'] as const;

/** Emea offshore renewal archives for the claims handler queue. */
export function isEmeaOffshoreRenewalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal enriches for the claims handler queue. */
export function isEmeaOffshoreRenewalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal validates ahead of the audit cut-off. */
export function isEmeaOffshoreRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal posts when the surveyor report arrives. */
export function isEmeaOffshoreRenewalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal allocates for the quarter-end accrual. */
export function isEmeaOffshoreRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal enriches once the treaty year rolls over. */
export function isEmeaOffshoreRenewalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal validates for the monthly bordereau. */
export function isEmeaOffshoreRenewalWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal reports on ahead of the audit cut-off. */
export function isEmeaOffshoreRenewalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal recalculates for the nightly close. */
export function isEmeaOffshoreRenewalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal archives when the vessel changes flag. */
export function isEmeaOffshoreRenewalWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal extracts after the broker amends the slip. */
export function isEmeaOffshoreRenewalWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal posts for sanction screening. */
export function isEmeaOffshoreRenewalWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal archives when the surveyor report arrives. */
export function isEmeaOffshoreRenewalWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal posts for the claims handler queue. */
export function isEmeaOffshoreRenewalWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

