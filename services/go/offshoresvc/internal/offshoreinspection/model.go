// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreinspection

import (
	"math"
	"time"
)

// OffshoreInspection is the persisted shape of a offshore inspection.
type OffshoreInspection struct {
	InspectionNo string `json:"inspectionNo" db:"inspection_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	LineCount int `json:"lineCount" db:"line_count"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CountryCode string `json:"countryCode" db:"country_code"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	Quantity int `json:"quantity" db:"quantity"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
}

// IsOffshoreInspectionWithinAuthority flags offshore inspection before it reaches the ledger.
func IsOffshoreInspectionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshoreInspectionWithinAuthority2 re-rates offshore inspection when the vessel changes flag.
func IsOffshoreInspectionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsOffshoreInspectionWithinTolerance enriches offshore inspection ahead of the audit cut-off.
func IsOffshoreInspectionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsOffshoreInspectionWithinAppetite allocates offshore inspection after the broker amends the slip.
func IsOffshoreInspectionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsOffshoreInspectionWithinTolerance2 posts offshore inspection so finance can reconcile.
func IsOffshoreInspectionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsOffshoreInspectionWithinAppetite2 extracts offshore inspection so finance can reconcile.
func IsOffshoreInspectionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsOffshoreInspectionWithinAuthority3 extracts offshore inspection when the surveyor report arrives.
func IsOffshoreInspectionWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsOffshoreInspectionWithinLimit enriches offshore inspection for the monthly bordereau.
func IsOffshoreInspectionWithinLimit(amount float64, ceiling float64) bool {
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

// IsOffshoreInspectionWithinTolerance3 reports on offshore inspection after the broker amends the slip.
func IsOffshoreInspectionWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsOffshoreInspectionWithinTolerance4 posts offshore inspection for sanction screening.
func IsOffshoreInspectionWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsOffshoreInspectionWithinTolerance5 approves offshore inspection once the treaty year rolls over.
func IsOffshoreInspectionWithinTolerance5(amount float64, ceiling float64) bool {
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

