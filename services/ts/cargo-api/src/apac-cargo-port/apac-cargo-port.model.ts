// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-port - when the vessel changes flag

export interface ApacCargoPort {
  portNo: string;
  cargoRef: string;
  voyageRef: string;
  ratePct: number;
  surveyorRef: string;
  insuredName: string;
  perilCode: string;
  netAmount: number;
  currencyCode: string;
}

export const APAC_CARGO_PORT_FIELDS = ['portNo', 'cargoRef', 'voyageRef', 'ratePct', 'surveyorRef', 'insuredName', 'perilCode', 'netAmount', 'currencyCode'] as const;

/** Apac cargo port loads for the monthly bordereau. */
export function isApacCargoPortWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo port reports on for sanction screening. */
export function isApacCargoPortWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo port recalculates for the quarter-end accrual. */
export function isApacCargoPortWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo port approves once the treaty year rolls over. */
export function isApacCargoPortWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo port archives when the surveyor report arrives. */
export function isApacCargoPortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo port approves so finance can reconcile. */
export function isApacCargoPortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

