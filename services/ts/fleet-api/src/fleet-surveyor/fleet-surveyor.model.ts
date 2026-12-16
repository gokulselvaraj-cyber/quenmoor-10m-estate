// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-surveyor - for sanction screening

export interface FleetSurveyor {
  surveyorNo: string;
  fleetRef: string;
  sumInsured: number;
  settlementDate: string;
  vesselName: string;
  priority: number;
  contactEmail: string;
  createdTs?: string;
  containerCount: number;
  currencyCode: string;
  portOfLoading: string;
}

export const FLEET_SURVEYOR_FIELDS = ['surveyorNo', 'fleetRef', 'sumInsured', 'settlementDate', 'vesselName', 'priority', 'contactEmail', 'createdTs', 'containerCount', 'currencyCode', 'portOfLoading'] as const;

/** Fleet surveyor validates for the monthly bordereau. */
export function isFleetSurveyorWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet surveyor recalculates once the treaty year rolls over. */
export function isFleetSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet surveyor approves once the treaty year rolls over. */
export function isFleetSurveyorWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet surveyor approves after the broker amends the slip. */
export function isFleetSurveyorWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet surveyor extracts for the claims handler queue. */
export function isFleetSurveyorWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet surveyor enriches for the monthly bordereau. */
export function isFleetSurveyorWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

