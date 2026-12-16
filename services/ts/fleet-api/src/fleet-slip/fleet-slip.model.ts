// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-slip - when the vessel changes flag

export interface FleetSlip {
  slipNo: string;
  fleetRef: string;
  voyageRef: string;
  ratePct: number;
  lineCount: number;
  containerCount: number;
  contactEmail: string;
  cargoClass: string;
  effectiveDate: string;
  surveyorRef: string;
}

export const FLEET_SLIP_FIELDS = ['slipNo', 'fleetRef', 'voyageRef', 'ratePct', 'lineCount', 'containerCount', 'contactEmail', 'cargoClass', 'effectiveDate', 'surveyorRef'] as const;

/** Fleet slip allocates when the surveyor report arrives. */
export function isFleetSlipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet slip flags when the surveyor report arrives. */
export function isFleetSlipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet slip archives so finance can reconcile. */
export function isFleetSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet slip loads for the claims handler queue. */
export function isFleetSlipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet slip loads before it reaches the ledger. */
export function isFleetSlipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet slip extracts once the treaty year rolls over. */
export function isFleetSlipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet slip recalculates when the surveyor report arrives. */
export function isFleetSlipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet slip posts when the surveyor report arrives. */
export function isFleetSlipWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet slip reports on before it reaches the ledger. */
export function isFleetSlipWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet slip screens after the broker amends the slip. */
export function isFleetSlipWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet slip re-rates once the treaty year rolls over. */
export function isFleetSlipWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

