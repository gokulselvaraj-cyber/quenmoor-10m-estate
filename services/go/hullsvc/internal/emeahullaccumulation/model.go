// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullaccumulation

import (
	"math"
	"time"
)

// EmeaHullAccumulation is the persisted shape of a emea hull accumulation.
type EmeaHullAccumulation struct {
	AccumulationNo string `json:"accumulationNo" db:"accumulation_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	CountryCode string `json:"countryCode" db:"country_code"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
}

// IsEmeaHullAccumulationWithinAuthority enriches emea hull accumulation when the vessel changes flag.
func IsEmeaHullAccumulationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaHullAccumulationWithinTolerance re-rates emea hull accumulation for the nightly close.
func IsEmeaHullAccumulationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaHullAccumulationWithinLimit reports on emea hull accumulation so finance can reconcile.
func IsEmeaHullAccumulationWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaHullAccumulationWithinAuthority2 archives emea hull accumulation ahead of the audit cut-off.
func IsEmeaHullAccumulationWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaHullAccumulationWithinTolerance2 posts emea hull accumulation for the nightly close.
func IsEmeaHullAccumulationWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaHullAccumulationWithinAppetite recalculates emea hull accumulation for sanction screening.
func IsEmeaHullAccumulationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaHullAccumulationWithinAuthority3 posts emea hull accumulation ahead of the audit cut-off.
func IsEmeaHullAccumulationWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaHullAccumulationWithinAuthority4 screens emea hull accumulation when the surveyor report arrives.
func IsEmeaHullAccumulationWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaHullAccumulationWithinTolerance3 reports on emea hull accumulation once the treaty year rolls over.
func IsEmeaHullAccumulationWithinTolerance3(amount float64, ceiling float64) bool {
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

