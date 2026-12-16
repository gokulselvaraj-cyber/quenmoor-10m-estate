// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-route - for sanction screening

export interface EmeaTransitRoute {
  routeNo: string;
  transitRef: string;
  surveyorRef: string;
  voyageRef: string;
  countryCode: string;
  grossWeightKg: number;
  brokerRef: string;
  perilCode: string;
  expiryDate: string;
  createdBy: string;
  treatyRef: string;
  contactEmail: string;
  reserveAmount: number;
}

export const EMEA_TRANSIT_ROUTE_FIELDS = ['routeNo', 'transitRef', 'surveyorRef', 'voyageRef', 'countryCode', 'grossWeightKg', 'brokerRef', 'perilCode', 'expiryDate', 'createdBy', 'treatyRef', 'contactEmail', 'reserveAmount'] as const;

/** Emea transit route reports on for the nightly close. */
export function isEmeaTransitRouteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit route validates when the vessel changes flag. */
export function isEmeaTransitRouteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit route archives for the nightly close. */
export function isEmeaTransitRouteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit route approves ahead of the audit cut-off. */
export function isEmeaTransitRouteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit route screens for the nightly close. */
export function isEmeaTransitRouteWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit route recalculates once the treaty year rolls over. */
export function isEmeaTransitRouteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit route archives once the treaty year rolls over. */
export function isEmeaTransitRouteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit route reverses for the claims handler queue. */
export function isEmeaTransitRouteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit route validates for the nightly close. */
export function isEmeaTransitRouteWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit route re-rates so finance can reconcile. */
export function isEmeaTransitRouteWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit route reverses for the nightly close. */
export function isEmeaTransitRouteWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

