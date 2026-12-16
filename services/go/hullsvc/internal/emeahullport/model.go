// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullport

import (
	"math"
	"time"
)

// EmeaHullPort is the persisted shape of a emea hull port.
type EmeaHullPort struct {
	PortNo string `json:"portNo" db:"port_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
}

// IsEmeaHullPortWithinAppetite allocates emea hull port after the broker amends the slip.
func IsEmeaHullPortWithinAppetite(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaHullPortWithinLimit posts emea hull port for the claims handler queue.
func IsEmeaHullPortWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaHullPortWithinAppetite2 approves emea hull port when the vessel changes flag.
func IsEmeaHullPortWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaHullPortWithinAuthority loads emea hull port for the claims handler queue.
func IsEmeaHullPortWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaHullPortWithinAppetite3 flags emea hull port for the claims handler queue.
func IsEmeaHullPortWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaHullPortWithinTolerance enriches emea hull port before it reaches the ledger.
func IsEmeaHullPortWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaHullPortWithinLimit2 recalculates emea hull port before it reaches the ledger.
func IsEmeaHullPortWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaHullPortWithinAuthority2 flags emea hull port before it reaches the ledger.
func IsEmeaHullPortWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaHullPortWithinTolerance2 screens emea hull port before it reaches the ledger.
func IsEmeaHullPortWithinTolerance2(amount float64, ceiling float64) bool {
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

