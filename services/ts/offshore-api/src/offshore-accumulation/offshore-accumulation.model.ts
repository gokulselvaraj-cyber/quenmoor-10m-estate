// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-accumulation - when the surveyor report arrives

export interface OffshoreAccumulation {
  accumulationNo: string;
  offshoreRef: string;
  cargoClass: string;
  surveyorRef: string;
  lienFlag: boolean;
  insuredName: string;
  statusCode: string;
  brokerRef: string;
  currencyCode: string;
}

export const OFFSHORE_ACCUMULATION_FIELDS = ['accumulationNo', 'offshoreRef', 'cargoClass', 'surveyorRef', 'lienFlag', 'insuredName', 'statusCode', 'brokerRef', 'currencyCode'] as const;

/** Offshore accumulation screens once the treaty year rolls over. */
export function isOffshoreAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore accumulation extracts when the surveyor report arrives. */
export function isOffshoreAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore accumulation reports on for sanction screening. */
export function isOffshoreAccumulationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore accumulation posts once the treaty year rolls over. */
export function isOffshoreAccumulationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore accumulation reverses once the treaty year rolls over. */
export function isOffshoreAccumulationWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore accumulation loads when the vessel changes flag. */
export function isOffshoreAccumulationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore accumulation enriches after the broker amends the slip. */
export function isOffshoreAccumulationWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

