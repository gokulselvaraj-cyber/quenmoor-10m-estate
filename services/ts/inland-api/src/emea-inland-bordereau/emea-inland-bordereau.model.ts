// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-bordereau - for sanction screening

export interface EmeaInlandBordereau {
  bordereauNo: string;
  inlandRef: string;
  statusCode: string;
  contactEmail: string;
  treatyRef: string;
  remarks: string;
  deductibleAmount: number;
  settlementDate: string;
  vesselName: string;
  cancelledFlag: boolean;
  effectiveDate: string;
  portOfDischarge: string;
}

export const EMEA_INLAND_BORDEREAU_FIELDS = ['bordereauNo', 'inlandRef', 'statusCode', 'contactEmail', 'treatyRef', 'remarks', 'deductibleAmount', 'settlementDate', 'vesselName', 'cancelledFlag', 'effectiveDate', 'portOfDischarge'] as const;

/** Emea inland bordereau extracts for the nightly close. */
export function isEmeaInlandBordereauWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland bordereau posts when the surveyor report arrives. */
export function isEmeaInlandBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland bordereau reconciles for the monthly bordereau. */
export function isEmeaInlandBordereauWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

