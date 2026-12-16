// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-binder - ahead of the audit cut-off

export interface EmeaFleetBinder {
  binderNo: string;
  fleetRef: string;
  brokerRef: string;
  cancelledFlag: boolean;
  reserveAmount: number;
  updatedTs?: string;
  settlementDate: string;
  statusCode: string;
  deductibleAmount: number;
  containerCount: number;
  voyageRef: string;
  grossAmount: number;
  surveyorRef: string;
}

export const EMEA_FLEET_BINDER_FIELDS = ['binderNo', 'fleetRef', 'brokerRef', 'cancelledFlag', 'reserveAmount', 'updatedTs', 'settlementDate', 'statusCode', 'deductibleAmount', 'containerCount', 'voyageRef', 'grossAmount', 'surveyorRef'] as const;

/** Emea fleet binder recalculates for the nightly close. */
export function isEmeaFleetBinderWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet binder reports on for sanction screening. */
export function isEmeaFleetBinderWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet binder allocates ahead of the audit cut-off. */
export function isEmeaFleetBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet binder archives when the vessel changes flag. */
export function isEmeaFleetBinderWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet binder reverses ahead of the audit cut-off. */
export function isEmeaFleetBinderWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet binder screens ahead of the audit cut-off. */
export function isEmeaFleetBinderWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet binder screens so finance can reconcile. */
export function isEmeaFleetBinderWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet binder recalculates for the quarter-end accrual. */
export function isEmeaFleetBinderWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

