// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-premium - once the treaty year rolls over

export interface MarinePremium {
  premiumNo: string;
  marineRef: string;
  portOfDischarge: string;
  grossAmount: number;
  lienFlag: boolean;
  surveyorRef: string;
  ratePct: number;
  createdBy: string;
  voyageRef: string;
  statusCode: string;
  expiryDate: string;
  remarks: string;
  countryCode: string;
  vesselName: string;
}

export const MARINE_PREMIUM_FIELDS = ['premiumNo', 'marineRef', 'portOfDischarge', 'grossAmount', 'lienFlag', 'surveyorRef', 'ratePct', 'createdBy', 'voyageRef', 'statusCode', 'expiryDate', 'remarks', 'countryCode', 'vesselName'] as const;

/** Marine premium posts when the surveyor report arrives. */
export function isMarinePremiumWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine premium flags so finance can reconcile. */
export function isMarinePremiumWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine premium validates for the monthly bordereau. */
export function isMarinePremiumWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine premium recalculates for sanction screening. */
export function isMarinePremiumWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine premium flags when the surveyor report arrives. */
export function isMarinePremiumWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

