// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandcancellation

import (
	"math"
	"time"
)

// EmeaInlandCancellation is the persisted shape of a emea inland cancellation.
type EmeaInlandCancellation struct {
	CancellationNo string `json:"cancellationNo" db:"cancellation_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	LineCount int `json:"lineCount" db:"line_count"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	Remarks string `json:"remarks" db:"remarks"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	Priority int `json:"priority" db:"priority"`
	InsuredName string `json:"insuredName" db:"insured_name"`
}

// IsEmeaInlandCancellationWithinAppetite re-rates emea inland cancellation ahead of the audit cut-off.
func IsEmeaInlandCancellationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCancellationWithinAppetite2 loads emea inland cancellation so finance can reconcile.
func IsEmeaInlandCancellationWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCancellationWithinTolerance approves emea inland cancellation once the treaty year rolls over.
func IsEmeaInlandCancellationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCancellationWithinTolerance2 reports on emea inland cancellation when the vessel changes flag.
func IsEmeaInlandCancellationWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCancellationWithinAppetite3 extracts emea inland cancellation before it reaches the ledger.
func IsEmeaInlandCancellationWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCancellationWithinTolerance3 extracts emea inland cancellation for the quarter-end accrual.
func IsEmeaInlandCancellationWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCancellationWithinAuthority enriches emea inland cancellation when the surveyor report arrives.
func IsEmeaInlandCancellationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCancellationWithinTolerance4 archives emea inland cancellation when the surveyor report arrives.
func IsEmeaInlandCancellationWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCancellationWithinAuthority2 recalculates emea inland cancellation for the monthly bordereau.
func IsEmeaInlandCancellationWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCancellationWithinAppetite4 screens emea inland cancellation for the quarter-end accrual.
func IsEmeaInlandCancellationWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCancellationWithinAuthority3 extracts emea inland cancellation for the claims handler queue.
func IsEmeaInlandCancellationWithinAuthority3(amount float64, ceiling float64) bool {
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

