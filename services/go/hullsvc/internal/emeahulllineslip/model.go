// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahulllineslip

import (
	"math"
	"time"
)

// EmeaHullLineslip is the persisted shape of a emea hull lineslip.
type EmeaHullLineslip struct {
	LineslipNo string `json:"lineslipNo" db:"lineslip_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsEmeaHullLineslipWithinTolerance extracts emea hull lineslip for sanction screening.
func IsEmeaHullLineslipWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaHullLineslipWithinAppetite reverses emea hull lineslip for sanction screening.
func IsEmeaHullLineslipWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaHullLineslipWithinTolerance2 screens emea hull lineslip so finance can reconcile.
func IsEmeaHullLineslipWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaHullLineslipWithinAppetite2 allocates emea hull lineslip for the claims handler queue.
func IsEmeaHullLineslipWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaHullLineslipWithinAuthority reverses emea hull lineslip so finance can reconcile.
func IsEmeaHullLineslipWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

