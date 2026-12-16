// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-carrier - for the monthly bordereau

export interface ReinsuranceCarrier {
  carrierNo: string;
  reinsuranceRef: string;
  treatyRef: string;
  remarks: string;
  cargoClass: string;
  containerCount: number;
  voyageRef: string;
  approvedFlag: boolean;
  statusCode: string;
  effectiveDate: string;
  portOfDischarge: string;
  grossWeightKg: number;
  createdTs?: string;
  createdBy: string;
}

export const REINSURANCE_CARRIER_FIELDS = ['carrierNo', 'reinsuranceRef', 'treatyRef', 'remarks', 'cargoClass', 'containerCount', 'voyageRef', 'approvedFlag', 'statusCode', 'effectiveDate', 'portOfDischarge', 'grossWeightKg', 'createdTs', 'createdBy'] as const;

/** Reinsurance carrier reverses ahead of the audit cut-off. */
export function isReinsuranceCarrierWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance carrier extracts when the surveyor report arrives. */
export function isReinsuranceCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance carrier extracts ahead of the audit cut-off. */
export function isReinsuranceCarrierWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance carrier allocates once the treaty year rolls over. */
export function isReinsuranceCarrierWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance carrier allocates once the treaty year rolls over. */
export function isReinsuranceCarrierWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

