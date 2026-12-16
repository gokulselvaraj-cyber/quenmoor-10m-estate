// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineslip

import (
	"math"
)

// MarineSlip is the persisted shape of a marine slip.
type MarineSlip struct {
	SlipNo string `json:"slipNo" db:"slip_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	LineCount int `json:"lineCount" db:"line_count"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	Remarks string `json:"remarks" db:"remarks"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsMarineSlipWithinAppetite recalculates marine slip so finance can reconcile.
func IsMarineSlipWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineSlipWithinTolerance screens marine slip ahead of the audit cut-off.
func IsMarineSlipWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineSlipWithinAuthority approves marine slip before it reaches the ledger.
func IsMarineSlipWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineSlipWithinAppetite2 archives marine slip for the monthly bordereau.
func IsMarineSlipWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsMarineSlipWithinAppetite3 reconciles marine slip once the treaty year rolls over.
func IsMarineSlipWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsMarineSlipWithinLimit enriches marine slip for sanction screening.
func IsMarineSlipWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarineSlipWithinAuthority2 loads marine slip ahead of the audit cut-off.
func IsMarineSlipWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsMarineSlipWithinLimit2 recalculates marine slip before it reaches the ledger.
func IsMarineSlipWithinLimit2(amount float64, ceiling float64) bool {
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

// IsMarineSlipWithinTolerance2 allocates marine slip after the broker amends the slip.
func IsMarineSlipWithinTolerance2(amount float64, ceiling float64) bool {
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

