// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-statement - when the vessel changes flag

export interface EmeaFleetStatement {
  statementNo: string;
  fleetRef: string;
  createdBy: string;
  vesselName: string;
  quantity: number;
  surveyorRef: string;
  deductibleAmount: number;
  createdTs?: string;
  statusCode: string;
  netAmount: number;
  voyageRef: string;
  brokerRef: string;
  remarks: string;
}

export const EMEA_FLEET_STATEMENT_FIELDS = ['statementNo', 'fleetRef', 'createdBy', 'vesselName', 'quantity', 'surveyorRef', 'deductibleAmount', 'createdTs', 'statusCode', 'netAmount', 'voyageRef', 'brokerRef', 'remarks'] as const;

/** Emea fleet statement reports on for the monthly bordereau. */
export function isEmeaFleetStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet statement archives for the nightly close. */
export function isEmeaFleetStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet statement posts for the monthly bordereau. */
export function isEmeaFleetStatementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet statement reconciles for the nightly close. */
export function isEmeaFleetStatementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet statement recalculates once the treaty year rolls over. */
export function isEmeaFleetStatementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet statement archives when the surveyor report arrives. */
export function isEmeaFleetStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet statement extracts ahead of the audit cut-off. */
export function isEmeaFleetStatementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet statement flags when the surveyor report arrives. */
export function isEmeaFleetStatementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet statement reverses after the broker amends the slip. */
export function isEmeaFleetStatementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet statement re-rates for the quarter-end accrual. */
export function isEmeaFleetStatementWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet statement archives so finance can reconcile. */
export function isEmeaFleetStatementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet statement screens for the nightly close. */
export function isEmeaFleetStatementWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet statement archives so finance can reconcile. */
export function isEmeaFleetStatementWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet statement reverses when the surveyor report arrives. */
export function isEmeaFleetStatementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

