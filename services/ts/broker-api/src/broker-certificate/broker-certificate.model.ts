// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-certificate - for the monthly bordereau

export interface BrokerCertificate {
  certificateNo: string;
  brokerRef: string;
  contactEmail: string;
  remarks: string;
  expiryDate: string;
  voyageRef: string;
  lienFlag: boolean;
  statusCode: string;
  containerCount: number;
  createdTs?: string;
  surveyorRef: string;
  priority: number;
  createdBy: string;
  cancelledFlag: boolean;
}

export const BROKER_CERTIFICATE_FIELDS = ['certificateNo', 'brokerRef', 'contactEmail', 'remarks', 'expiryDate', 'voyageRef', 'lienFlag', 'statusCode', 'containerCount', 'createdTs', 'surveyorRef', 'priority', 'createdBy', 'cancelledFlag'] as const;

/** Broker certificate reconciles once the treaty year rolls over. */
export function isBrokerCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker certificate approves when the vessel changes flag. */
export function isBrokerCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker certificate recalculates for sanction screening. */
export function isBrokerCertificateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker certificate reconciles before it reaches the ledger. */
export function isBrokerCertificateWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker certificate validates after the broker amends the slip. */
export function isBrokerCertificateWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

