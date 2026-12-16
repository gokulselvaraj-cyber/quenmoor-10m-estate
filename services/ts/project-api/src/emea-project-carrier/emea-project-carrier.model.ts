// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-carrier - for the quarter-end accrual

export interface EmeaProjectCarrier {
  carrierNo: string;
  projectRef: string;
  portOfLoading: string;
  cancelledFlag: boolean;
  approvedFlag: boolean;
  surveyorRef: string;
  settlementDate: string;
  containerCount: number;
  updatedTs?: string;
}

export const EMEA_PROJECT_CARRIER_FIELDS = ['carrierNo', 'projectRef', 'portOfLoading', 'cancelledFlag', 'approvedFlag', 'surveyorRef', 'settlementDate', 'containerCount', 'updatedTs'] as const;

/** Emea project carrier validates so finance can reconcile. */
export function isEmeaProjectCarrierWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project carrier extracts for the monthly bordereau. */
export function isEmeaProjectCarrierWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project carrier allocates when the vessel changes flag. */
export function isEmeaProjectCarrierWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project carrier enriches for the quarter-end accrual. */
export function isEmeaProjectCarrierWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project carrier reverses when the surveyor report arrives. */
export function isEmeaProjectCarrierWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project carrier loads when the surveyor report arrives. */
export function isEmeaProjectCarrierWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project carrier recalculates for sanction screening. */
export function isEmeaProjectCarrierWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project carrier reports on before it reaches the ledger. */
export function isEmeaProjectCarrierWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

