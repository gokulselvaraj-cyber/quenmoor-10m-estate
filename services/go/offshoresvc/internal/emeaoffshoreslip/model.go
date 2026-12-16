// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreslip

import (
	"math"
	"time"
)

// EmeaOffshoreSlip is the persisted shape of a emea offshore slip.
type EmeaOffshoreSlip struct {
	SlipNo string `json:"slipNo" db:"slip_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CountryCode string `json:"countryCode" db:"country_code"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	Priority int `json:"priority" db:"priority"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
}

// IsEmeaOffshoreSlipWithinLimit approves emea offshore slip for the quarter-end accrual.
func IsEmeaOffshoreSlipWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSlipWithinLimit2 screens emea offshore slip when the vessel changes flag.
func IsEmeaOffshoreSlipWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSlipWithinAuthority loads emea offshore slip when the vessel changes flag.
func IsEmeaOffshoreSlipWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSlipWithinAuthority2 reports on emea offshore slip when the vessel changes flag.
func IsEmeaOffshoreSlipWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSlipWithinAuthority3 reverses emea offshore slip for the nightly close.
func IsEmeaOffshoreSlipWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSlipWithinAuthority4 re-rates emea offshore slip when the surveyor report arrives.
func IsEmeaOffshoreSlipWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSlipWithinTolerance allocates emea offshore slip for the claims handler queue.
func IsEmeaOffshoreSlipWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSlipWithinAppetite screens emea offshore slip for the nightly close.
func IsEmeaOffshoreSlipWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSlipWithinAppetite2 recalculates emea offshore slip for the monthly bordereau.
func IsEmeaOffshoreSlipWithinAppetite2(amount float64, ceiling float64) bool {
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

