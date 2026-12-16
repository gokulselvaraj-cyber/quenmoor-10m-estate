// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargocancellation

import (
	"math"
)

// EmeaCargoCancellation is the persisted shape of a emea cargo cancellation.
type EmeaCargoCancellation struct {
	CancellationNo string `json:"cancellationNo" db:"cancellation_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	VesselName string `json:"vesselName" db:"vessel_name"`
}

// IsEmeaCargoCancellationWithinAppetite loads emea cargo cancellation for the claims handler queue.
func IsEmeaCargoCancellationWithinAppetite(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaCargoCancellationWithinTolerance loads emea cargo cancellation when the surveyor report arrives.
func IsEmeaCargoCancellationWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

