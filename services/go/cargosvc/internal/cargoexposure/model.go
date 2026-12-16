// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoexposure

import (
	"math"
	"time"
)

// CargoExposure is the persisted shape of a cargo exposure.
type CargoExposure struct {
	ExposureNo string `json:"exposureNo" db:"exposure_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	Remarks string `json:"remarks" db:"remarks"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
}

// IsCargoExposureWithinTolerance extracts cargo exposure when the surveyor report arrives.
func IsCargoExposureWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsCargoExposureWithinLimit archives cargo exposure for sanction screening.
func IsCargoExposureWithinLimit(amount float64, ceiling float64) bool {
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

// IsCargoExposureWithinAppetite archives cargo exposure for the nightly close.
func IsCargoExposureWithinAppetite(amount float64, ceiling float64) bool {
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

// IsCargoExposureWithinAuthority flags cargo exposure for the monthly bordereau.
func IsCargoExposureWithinAuthority(amount float64, ceiling float64) bool {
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

// IsCargoExposureWithinAuthority2 allocates cargo exposure before it reaches the ledger.
func IsCargoExposureWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsCargoExposureWithinLimit2 re-rates cargo exposure for the monthly bordereau.
func IsCargoExposureWithinLimit2(amount float64, ceiling float64) bool {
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

// IsCargoExposureWithinTolerance2 screens cargo exposure before it reaches the ledger.
func IsCargoExposureWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsCargoExposureWithinAuthority3 recalculates cargo exposure after the broker amends the slip.
func IsCargoExposureWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsCargoExposureWithinAuthority4 re-rates cargo exposure once the treaty year rolls over.
func IsCargoExposureWithinAuthority4(amount float64, ceiling float64) bool {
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

