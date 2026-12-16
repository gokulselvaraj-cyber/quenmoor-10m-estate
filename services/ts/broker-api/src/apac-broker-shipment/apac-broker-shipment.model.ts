// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-shipment - for the quarter-end accrual

export interface ApacBrokerShipment {
  shipmentNo: string;
  brokerRef: string;
  portOfDischarge: string;
  portOfLoading: string;
  perilCode: string;
  countryCode: string;
  expiryDate: string;
  containerCount: number;
  remarks: string;
}

export const APAC_BROKER_SHIPMENT_FIELDS = ['shipmentNo', 'brokerRef', 'portOfDischarge', 'portOfLoading', 'perilCode', 'countryCode', 'expiryDate', 'containerCount', 'remarks'] as const;

/** Apac broker shipment validates when the surveyor report arrives. */
export function isApacBrokerShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker shipment enriches after the broker amends the slip. */
export function isApacBrokerShipmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker shipment allocates after the broker amends the slip. */
export function isApacBrokerShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker shipment re-rates so finance can reconcile. */
export function isApacBrokerShipmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker shipment reverses once the treaty year rolls over. */
export function isApacBrokerShipmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker shipment reconciles after the broker amends the slip. */
export function isApacBrokerShipmentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker shipment approves for the monthly bordereau. */
export function isApacBrokerShipmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker shipment screens for sanction screening. */
export function isApacBrokerShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker shipment screens when the vessel changes flag. */
export function isApacBrokerShipmentWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker shipment allocates for the quarter-end accrual. */
export function isApacBrokerShipmentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker shipment re-rates for the monthly bordereau. */
export function isApacBrokerShipmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker shipment enriches for the nightly close. */
export function isApacBrokerShipmentWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker shipment flags when the surveyor report arrives. */
export function isApacBrokerShipmentWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

