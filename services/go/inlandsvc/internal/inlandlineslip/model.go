// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandlineslip

import (
	"math"
)

// InlandLineslip is the persisted shape of a inland lineslip.
type InlandLineslip struct {
	LineslipNo string `json:"lineslipNo" db:"lineslip_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	Priority int `json:"priority" db:"priority"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	LineCount int `json:"lineCount" db:"line_count"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
}

// IsInlandLineslipWithinAuthority reports on inland lineslip ahead of the audit cut-off.
func IsInlandLineslipWithinAuthority(amount float64, ceiling float64) bool {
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

// IsInlandLineslipWithinAuthority2 posts inland lineslip for sanction screening.
func IsInlandLineslipWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsInlandLineslipWithinAuthority3 reports on inland lineslip for the quarter-end accrual.
func IsInlandLineslipWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsInlandLineslipWithinLimit allocates inland lineslip when the vessel changes flag.
func IsInlandLineslipWithinLimit(amount float64, ceiling float64) bool {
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

// IsInlandLineslipWithinAuthority4 flags inland lineslip for the nightly close.
func IsInlandLineslipWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsInlandLineslipWithinTolerance posts inland lineslip for sanction screening.
func IsInlandLineslipWithinTolerance(amount float64, ceiling float64) bool {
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

// IsInlandLineslipWithinAuthority5 enriches inland lineslip once the treaty year rolls over.
func IsInlandLineslipWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsInlandLineslipWithinTolerance2 extracts inland lineslip when the surveyor report arrives.
func IsInlandLineslipWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsInlandLineslipWithinAuthority6 validates inland lineslip when the vessel changes flag.
func IsInlandLineslipWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsInlandLineslipWithinAppetite approves inland lineslip for the claims handler queue.
func IsInlandLineslipWithinAppetite(amount float64, ceiling float64) bool {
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

