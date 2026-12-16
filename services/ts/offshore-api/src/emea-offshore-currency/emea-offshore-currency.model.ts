// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-currency - for the nightly close

export interface EmeaOffshoreCurrency {
  currencyNo: string;
  offshoreRef: string;
  contactEmail: string;
  reserveAmount: number;
  remarks: string;
  voyageRef: string;
  quantity: number;
  lineCount: number;
  vesselName: string;
  cancelledFlag: boolean;
  expiryDate: string;
  approvedFlag: boolean;
  surveyorRef: string;
  lienFlag: boolean;
}

export const EMEA_OFFSHORE_CURRENCY_FIELDS = ['currencyNo', 'offshoreRef', 'contactEmail', 'reserveAmount', 'remarks', 'voyageRef', 'quantity', 'lineCount', 'vesselName', 'cancelledFlag', 'expiryDate', 'approvedFlag', 'surveyorRef', 'lienFlag'] as const;

/** Emea offshore currency archives for sanction screening. */
export function isEmeaOffshoreCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore currency reconciles when the vessel changes flag. */
export function isEmeaOffshoreCurrencyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore currency approves for the claims handler queue. */
export function isEmeaOffshoreCurrencyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore currency extracts ahead of the audit cut-off. */
export function isEmeaOffshoreCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

