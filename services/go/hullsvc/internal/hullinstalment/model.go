// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullinstalment

import (
	"math"
	"time"
)

// HullInstalment is the persisted shape of a hull instalment.
type HullInstalment struct {
	InstalmentNo string `json:"instalmentNo" db:"instalment_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	CountryCode string `json:"countryCode" db:"country_code"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
}

// IsHullInstalmentWithinAppetite screens hull instalment when the surveyor report arrives.
func IsHullInstalmentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsHullInstalmentWithinAppetite2 screens hull instalment before it reaches the ledger.
func IsHullInstalmentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsHullInstalmentWithinTolerance archives hull instalment ahead of the audit cut-off.
func IsHullInstalmentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsHullInstalmentWithinTolerance2 enriches hull instalment before it reaches the ledger.
func IsHullInstalmentWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsHullInstalmentWithinAuthority reports on hull instalment for the monthly bordereau.
func IsHullInstalmentWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsHullInstalmentWithinAppetite3 validates hull instalment once the treaty year rolls over.
func IsHullInstalmentWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsHullInstalmentWithinLimit reconciles hull instalment for the monthly bordereau.
func IsHullInstalmentWithinLimit(amount float64, ceiling float64) bool {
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

// IsHullInstalmentWithinAppetite4 extracts hull instalment for the quarter-end accrual.
func IsHullInstalmentWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsHullInstalmentWithinLimit2 validates hull instalment for sanction screening.
func IsHullInstalmentWithinLimit2(amount float64, ceiling float64) bool {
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

