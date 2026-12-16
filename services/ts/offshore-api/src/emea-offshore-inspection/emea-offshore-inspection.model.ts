// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-inspection - for the quarter-end accrual

export interface EmeaOffshoreInspection {
  inspectionNo: string;
  offshoreRef: string;
  perilCode: string;
  sumInsured: number;
  deductibleAmount: number;
  grossWeightKg: number;
  reserveAmount: number;
  surveyorRef: string;
  createdBy: string;
  brokerRef: string;
  containerCount: number;
  taxAmount: number;
  statusCode: string;
}

export const EMEA_OFFSHORE_INSPECTION_FIELDS = ['inspectionNo', 'offshoreRef', 'perilCode', 'sumInsured', 'deductibleAmount', 'grossWeightKg', 'reserveAmount', 'surveyorRef', 'createdBy', 'brokerRef', 'containerCount', 'taxAmount', 'statusCode'] as const;

/** Emea offshore inspection screens when the surveyor report arrives. */
export function isEmeaOffshoreInspectionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection posts for the nightly close. */
export function isEmeaOffshoreInspectionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection extracts for the monthly bordereau. */
export function isEmeaOffshoreInspectionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore inspection approves when the surveyor report arrives. */
export function isEmeaOffshoreInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

