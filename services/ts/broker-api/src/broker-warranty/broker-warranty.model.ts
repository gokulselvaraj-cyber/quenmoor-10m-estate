// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-warranty - for the monthly bordereau

export interface BrokerWarranty {
  warrantyNo: string;
  brokerRef: string;
  insuredName: string;
  containerCount: number;
  vesselName: string;
  sumInsured: number;
  portOfDischarge: string;
  deductibleAmount: number;
  cancelledFlag: boolean;
  contactEmail: string;
  approvedFlag: boolean;
  voyageRef: string;
}

export const BROKER_WARRANTY_FIELDS = ['warrantyNo', 'brokerRef', 'insuredName', 'containerCount', 'vesselName', 'sumInsured', 'portOfDischarge', 'deductibleAmount', 'cancelledFlag', 'contactEmail', 'approvedFlag', 'voyageRef'] as const;

/** Broker warranty loads once the treaty year rolls over. */
export function isBrokerWarrantyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker warranty extracts for the quarter-end accrual. */
export function isBrokerWarrantyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker warranty flags once the treaty year rolls over. */
export function isBrokerWarrantyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker warranty validates so finance can reconcile. */
export function isBrokerWarrantyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker warranty allocates for the nightly close. */
export function isBrokerWarrantyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker warranty screens for sanction screening. */
export function isBrokerWarrantyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker warranty posts ahead of the audit cut-off. */
export function isBrokerWarrantyWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker warranty reports on so finance can reconcile. */
export function isBrokerWarrantyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker warranty loads for the claims handler queue. */
export function isBrokerWarrantyWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker warranty archives when the surveyor report arrives. */
export function isBrokerWarrantyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker warranty allocates ahead of the audit cut-off. */
export function isBrokerWarrantyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker warranty re-rates for sanction screening. */
export function isBrokerWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker warranty posts for the monthly bordereau. */
export function isBrokerWarrantyWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

