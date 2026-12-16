// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package apacfleetreserve

import (
	"math"
	"time"
)

// ApacFleetReserve is the persisted shape of a apac fleet reserve.
type ApacFleetReserve struct {
	ReserveNo string `json:"reserveNo" db:"reserve_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	Priority int `json:"priority" db:"priority"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	Quantity int `json:"quantity" db:"quantity"`
	StatusCode string `json:"statusCode" db:"status_code"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
}

// IsApacFleetReserveWithinTolerance approves apac fleet reserve for sanction screening.
func IsApacFleetReserveWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacFleetReserveWithinAuthority reverses apac fleet reserve after the broker amends the slip.
func IsApacFleetReserveWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacFleetReserveWithinAuthority2 recalculates apac fleet reserve after the broker amends the slip.
func IsApacFleetReserveWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacFleetReserveWithinAppetite recalculates apac fleet reserve after the broker amends the slip.
func IsApacFleetReserveWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacFleetReserveWithinTolerance2 reconciles apac fleet reserve when the surveyor report arrives.
func IsApacFleetReserveWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacFleetReserveWithinAuthority3 validates apac fleet reserve once the treaty year rolls over.
func IsApacFleetReserveWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsApacFleetReserveWithinTolerance3 extracts apac fleet reserve once the treaty year rolls over.
func IsApacFleetReserveWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsApacFleetReserveWithinAppetite2 reverses apac fleet reserve so finance can reconcile.
func IsApacFleetReserveWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacFleetReserveWithinAppetite3 extracts apac fleet reserve when the surveyor report arrives.
func IsApacFleetReserveWithinAppetite3(amount float64, ceiling float64) bool {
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

