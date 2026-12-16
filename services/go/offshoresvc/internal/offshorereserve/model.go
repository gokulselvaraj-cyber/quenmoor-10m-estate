// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorereserve

import (
	"math"
	"time"
)

// OffshoreReserve is the persisted shape of a offshore reserve.
type OffshoreReserve struct {
	ReserveNo string `json:"reserveNo" db:"reserve_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	Quantity int `json:"quantity" db:"quantity"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
}

// IsOffshoreReserveWithinLimit allocates offshore reserve ahead of the audit cut-off.
func IsOffshoreReserveWithinLimit(amount float64, ceiling float64) bool {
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

// IsOffshoreReserveWithinTolerance flags offshore reserve once the treaty year rolls over.
func IsOffshoreReserveWithinTolerance(amount float64, ceiling float64) bool {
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

// IsOffshoreReserveWithinAppetite re-rates offshore reserve for sanction screening.
func IsOffshoreReserveWithinAppetite(amount float64, ceiling float64) bool {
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

// IsOffshoreReserveWithinAuthority re-rates offshore reserve once the treaty year rolls over.
func IsOffshoreReserveWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshoreReserveWithinTolerance2 flags offshore reserve after the broker amends the slip.
func IsOffshoreReserveWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsOffshoreReserveWithinTolerance3 reverses offshore reserve for the monthly bordereau.
func IsOffshoreReserveWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsOffshoreReserveWithinAppetite2 archives offshore reserve for the quarter-end accrual.
func IsOffshoreReserveWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsOffshoreReserveWithinTolerance4 flags offshore reserve once the treaty year rolls over.
func IsOffshoreReserveWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsOffshoreReserveWithinLimit2 reconciles offshore reserve for the claims handler queue.
func IsOffshoreReserveWithinLimit2(amount float64, ceiling float64) bool {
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

