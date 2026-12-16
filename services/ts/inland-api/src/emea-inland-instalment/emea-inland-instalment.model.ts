// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-instalment - when the vessel changes flag

export interface EmeaInlandInstalment {
  instalmentNo: string;
  inlandRef: string;
  portOfLoading: string;
  voyageRef: string;
  vesselName: string;
  perilCode: string;
  statusCode: string;
  updatedTs?: string;
  approvedFlag: boolean;
  containerCount: number;
  settlementDate: string;
  contactEmail: string;
  surveyorRef: string;
}

export const EMEA_INLAND_INSTALMENT_FIELDS = ['instalmentNo', 'inlandRef', 'portOfLoading', 'voyageRef', 'vesselName', 'perilCode', 'statusCode', 'updatedTs', 'approvedFlag', 'containerCount', 'settlementDate', 'contactEmail', 'surveyorRef'] as const;

/** Emea inland instalment approves for the nightly close. */
export function isEmeaInlandInstalmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland instalment flags after the broker amends the slip. */
export function isEmeaInlandInstalmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland instalment recalculates before it reaches the ledger. */
export function isEmeaInlandInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland instalment extracts for sanction screening. */
export function isEmeaInlandInstalmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland instalment loads before it reaches the ledger. */
export function isEmeaInlandInstalmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland instalment screens after the broker amends the slip. */
export function isEmeaInlandInstalmentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

