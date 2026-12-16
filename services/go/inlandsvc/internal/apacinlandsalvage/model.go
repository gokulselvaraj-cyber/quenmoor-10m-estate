// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package apacinlandsalvage

import (
	"math"
)

// ApacInlandSalvage is the persisted shape of a apac inland salvage.
type ApacInlandSalvage struct {
	SalvageNo string `json:"salvageNo" db:"salvage_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	StatusCode string `json:"statusCode" db:"status_code"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	Remarks string `json:"remarks" db:"remarks"`
	Quantity int `json:"quantity" db:"quantity"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	CountryCode string `json:"countryCode" db:"country_code"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
}

// IsApacInlandSalvageWithinTolerance approves apac inland salvage before it reaches the ledger.
func IsApacInlandSalvageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacInlandSalvageWithinAppetite approves apac inland salvage before it reaches the ledger.
func IsApacInlandSalvageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacInlandSalvageWithinLimit enriches apac inland salvage once the treaty year rolls over.
func IsApacInlandSalvageWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacInlandSalvageWithinAuthority re-rates apac inland salvage for the nightly close.
func IsApacInlandSalvageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacInlandSalvageWithinAppetite2 enriches apac inland salvage for the nightly close.
func IsApacInlandSalvageWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacInlandSalvageWithinLimit2 recalculates apac inland salvage when the vessel changes flag.
func IsApacInlandSalvageWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacInlandSalvageWithinTolerance2 screens apac inland salvage once the treaty year rolls over.
func IsApacInlandSalvageWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacInlandSalvageWithinTolerance3 archives apac inland salvage for the claims handler queue.
func IsApacInlandSalvageWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsApacInlandSalvageWithinTolerance4 recalculates apac inland salvage when the vessel changes flag.
func IsApacInlandSalvageWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsApacInlandSalvageWithinTolerance5 re-rates apac inland salvage for the monthly bordereau.
func IsApacInlandSalvageWithinTolerance5(amount float64, ceiling float64) bool {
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

