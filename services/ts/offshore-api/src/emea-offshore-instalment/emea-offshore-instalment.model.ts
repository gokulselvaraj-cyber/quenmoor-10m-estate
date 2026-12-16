// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-instalment - when the surveyor report arrives

export interface EmeaOffshoreInstalment {
  instalmentNo: string;
  offshoreRef: string;
  taxAmount: number;
  lineCount: number;
  vesselName: string;
  insuredName: string;
  containerCount: number;
  remarks: string;
  sumInsured: number;
  surveyorRef: string;
  treatyRef: string;
  lienFlag: boolean;
  voyageRef: string;
  expiryDate: string;
}

export const EMEA_OFFSHORE_INSTALMENT_FIELDS = ['instalmentNo', 'offshoreRef', 'taxAmount', 'lineCount', 'vesselName', 'insuredName', 'containerCount', 'remarks', 'sumInsured', 'surveyorRef', 'treatyRef', 'lienFlag', 'voyageRef', 'expiryDate'] as const;

/** Emea offshore instalment posts for the quarter-end accrual. */
export function isEmeaOffshoreInstalmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore instalment loads for the nightly close. */
export function isEmeaOffshoreInstalmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore instalment reports on once the treaty year rolls over. */
export function isEmeaOffshoreInstalmentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore instalment loads for the claims handler queue. */
export function isEmeaOffshoreInstalmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore instalment screens before it reaches the ledger. */
export function isEmeaOffshoreInstalmentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore instalment posts when the vessel changes flag. */
export function isEmeaOffshoreInstalmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore instalment flags for the quarter-end accrual. */
export function isEmeaOffshoreInstalmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

