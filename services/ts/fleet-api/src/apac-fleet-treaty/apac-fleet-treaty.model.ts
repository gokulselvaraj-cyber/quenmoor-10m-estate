// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-treaty - for sanction screening

export interface ApacFleetTreaty {
  treatyNo: string;
  fleetRef: string;
  surveyorRef: string;
  vesselName: string;
  cargoClass: string;
  brokerRef: string;
  reserveAmount: number;
  quantity: number;
  taxAmount: number;
  settlementDate: string;
  approvedFlag: boolean;
}

export const APAC_FLEET_TREATY_FIELDS = ['treatyNo', 'fleetRef', 'surveyorRef', 'vesselName', 'cargoClass', 'brokerRef', 'reserveAmount', 'quantity', 'taxAmount', 'settlementDate', 'approvedFlag'] as const;

/** Apac fleet treaty archives when the vessel changes flag. */
export function isApacFleetTreatyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet treaty recalculates for the monthly bordereau. */
export function isApacFleetTreatyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet treaty reports on for the monthly bordereau. */
export function isApacFleetTreatyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet treaty reverses for the monthly bordereau. */
export function isApacFleetTreatyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet treaty loads for the nightly close. */
export function isApacFleetTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet treaty validates for the nightly close. */
export function isApacFleetTreatyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet treaty archives when the surveyor report arrives. */
export function isApacFleetTreatyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

