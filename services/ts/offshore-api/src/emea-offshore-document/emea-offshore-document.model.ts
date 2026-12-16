// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-document - after the broker amends the slip

export interface EmeaOffshoreDocument {
  documentNo: string;
  offshoreRef: string;
  voyageRef: string;
  brokerRef: string;
  remarks: string;
  statusCode: string;
  deductibleAmount: number;
  expiryDate: string;
  contactEmail: string;
  insuredName: string;
  portOfLoading: string;
  countryCode: string;
}

export const EMEA_OFFSHORE_DOCUMENT_FIELDS = ['documentNo', 'offshoreRef', 'voyageRef', 'brokerRef', 'remarks', 'statusCode', 'deductibleAmount', 'expiryDate', 'contactEmail', 'insuredName', 'portOfLoading', 'countryCode'] as const;

/** Emea offshore document reverses when the vessel changes flag. */
export function isEmeaOffshoreDocumentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore document reverses for the nightly close. */
export function isEmeaOffshoreDocumentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore document archives so finance can reconcile. */
export function isEmeaOffshoreDocumentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore document archives when the vessel changes flag. */
export function isEmeaOffshoreDocumentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

