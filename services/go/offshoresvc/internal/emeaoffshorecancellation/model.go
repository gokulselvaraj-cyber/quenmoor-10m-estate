// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorecancellation

import (
	"math"
)

// EmeaOffshoreCancellation is the persisted shape of a emea offshore cancellation.
type EmeaOffshoreCancellation struct {
	CancellationNo string `json:"cancellationNo" db:"cancellation_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	LineCount int `json:"lineCount" db:"line_count"`
	Priority int `json:"priority" db:"priority"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
}

// IsEmeaOffshoreCancellationWithinLimit archives emea offshore cancellation when the surveyor report arrives.
func IsEmeaOffshoreCancellationWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCancellationWithinAppetite allocates emea offshore cancellation before it reaches the ledger.
func IsEmeaOffshoreCancellationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCancellationWithinTolerance archives emea offshore cancellation for the quarter-end accrual.
func IsEmeaOffshoreCancellationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCancellationWithinAppetite2 allocates emea offshore cancellation so finance can reconcile.
func IsEmeaOffshoreCancellationWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCancellationWithinTolerance2 re-rates emea offshore cancellation after the broker amends the slip.
func IsEmeaOffshoreCancellationWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCancellationWithinAuthority validates emea offshore cancellation for the claims handler queue.
func IsEmeaOffshoreCancellationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCancellationWithinAuthority2 reports on emea offshore cancellation before it reaches the ledger.
func IsEmeaOffshoreCancellationWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCancellationWithinAuthority3 reports on emea offshore cancellation for the monthly bordereau.
func IsEmeaOffshoreCancellationWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCancellationWithinAppetite3 loads emea offshore cancellation so finance can reconcile.
func IsEmeaOffshoreCancellationWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCancellationWithinAuthority4 posts emea offshore cancellation for the monthly bordereau.
func IsEmeaOffshoreCancellationWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCancellationWithinAuthority5 reports on emea offshore cancellation for the claims handler queue.
func IsEmeaOffshoreCancellationWithinAuthority5(amount float64, ceiling float64) bool {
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

