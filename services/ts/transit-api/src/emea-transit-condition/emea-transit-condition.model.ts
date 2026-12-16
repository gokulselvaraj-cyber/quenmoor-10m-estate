// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-condition - when the vessel changes flag

export interface EmeaTransitCondition {
  conditionNo: string;
  transitRef: string;
  lienFlag: boolean;
  approvedFlag: boolean;
  reserveAmount: number;
  cargoClass: string;
  createdBy: string;
  treatyRef: string;
  surveyorRef: string;
  portOfLoading: string;
  lineCount: number;
}

export const EMEA_TRANSIT_CONDITION_FIELDS = ['conditionNo', 'transitRef', 'lienFlag', 'approvedFlag', 'reserveAmount', 'cargoClass', 'createdBy', 'treatyRef', 'surveyorRef', 'portOfLoading', 'lineCount'] as const;

/** Emea transit condition archives when the vessel changes flag. */
export function isEmeaTransitConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit condition extracts when the surveyor report arrives. */
export function isEmeaTransitConditionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit condition enriches after the broker amends the slip. */
export function isEmeaTransitConditionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit condition archives for the nightly close. */
export function isEmeaTransitConditionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit condition reverses when the vessel changes flag. */
export function isEmeaTransitConditionWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit condition screens before it reaches the ledger. */
export function isEmeaTransitConditionWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

