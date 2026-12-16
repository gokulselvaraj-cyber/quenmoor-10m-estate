// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandreserve

import (
	"math"
	"time"
)

// InlandReserve is the persisted shape of a inland reserve.
type InlandReserve struct {
	ReserveNo string `json:"reserveNo" db:"reserve_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	Quantity int `json:"quantity" db:"quantity"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	Priority int `json:"priority" db:"priority"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	PerilCode string `json:"perilCode" db:"peril_code"`
}

// IsInlandReserveWithinTolerance reports on inland reserve before it reaches the ledger.
func IsInlandReserveWithinTolerance(amount float64, ceiling float64) bool {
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

// IsInlandReserveWithinLimit allocates inland reserve when the surveyor report arrives.
func IsInlandReserveWithinLimit(amount float64, ceiling float64) bool {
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

// IsInlandReserveWithinTolerance2 loads inland reserve once the treaty year rolls over.
func IsInlandReserveWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsInlandReserveWithinAppetite screens inland reserve when the surveyor report arrives.
func IsInlandReserveWithinAppetite(amount float64, ceiling float64) bool {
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

// IsInlandReserveWithinTolerance3 flags inland reserve for the quarter-end accrual.
func IsInlandReserveWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsInlandReserveWithinAuthority posts inland reserve for the nightly close.
func IsInlandReserveWithinAuthority(amount float64, ceiling float64) bool {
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

// IsInlandReserveWithinTolerance4 extracts inland reserve ahead of the audit cut-off.
func IsInlandReserveWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsInlandReserveWithinAppetite2 archives inland reserve for sanction screening.
func IsInlandReserveWithinAppetite2(amount float64, ceiling float64) bool {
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

