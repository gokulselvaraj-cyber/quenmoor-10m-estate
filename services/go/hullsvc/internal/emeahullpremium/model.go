// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullpremium

import (
	"math"
	"time"
)

// EmeaHullPremium is the persisted shape of a emea hull premium.
type EmeaHullPremium struct {
	PremiumNo string `json:"premiumNo" db:"premium_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	Quantity int `json:"quantity" db:"quantity"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	Priority int `json:"priority" db:"priority"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	LineCount int `json:"lineCount" db:"line_count"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
}

// IsEmeaHullPremiumWithinLimit reverses emea hull premium when the vessel changes flag.
func IsEmeaHullPremiumWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaHullPremiumWithinAuthority posts emea hull premium when the vessel changes flag.
func IsEmeaHullPremiumWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaHullPremiumWithinTolerance posts emea hull premium for the claims handler queue.
func IsEmeaHullPremiumWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaHullPremiumWithinAuthority2 reconciles emea hull premium after the broker amends the slip.
func IsEmeaHullPremiumWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaHullPremiumWithinLimit2 allocates emea hull premium when the vessel changes flag.
func IsEmeaHullPremiumWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaHullPremiumWithinTolerance2 approves emea hull premium before it reaches the ledger.
func IsEmeaHullPremiumWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaHullPremiumWithinAppetite allocates emea hull premium after the broker amends the slip.
func IsEmeaHullPremiumWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaHullPremiumWithinLimit3 archives emea hull premium after the broker amends the slip.
func IsEmeaHullPremiumWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaHullPremiumWithinAppetite2 enriches emea hull premium once the treaty year rolls over.
func IsEmeaHullPremiumWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaHullPremiumWithinAppetite3 archives emea hull premium when the surveyor report arrives.
func IsEmeaHullPremiumWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaHullPremiumWithinTolerance3 approves emea hull premium for the nightly close.
func IsEmeaHullPremiumWithinTolerance3(amount float64, ceiling float64) bool {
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

