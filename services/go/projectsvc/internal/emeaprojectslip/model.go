// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectslip

import (
	"math"
	"time"
)

// EmeaProjectSlip is the persisted shape of a emea project slip.
type EmeaProjectSlip struct {
	SlipNo string `json:"slipNo" db:"slip_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	Quantity int `json:"quantity" db:"quantity"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	LineCount int `json:"lineCount" db:"line_count"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	StatusCode string `json:"statusCode" db:"status_code"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
}

// IsEmeaProjectSlipWithinTolerance recalculates emea project slip before it reaches the ledger.
func IsEmeaProjectSlipWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaProjectSlipWithinTolerance2 re-rates emea project slip when the vessel changes flag.
func IsEmeaProjectSlipWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectSlipWithinAuthority allocates emea project slip for the monthly bordereau.
func IsEmeaProjectSlipWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaProjectSlipWithinTolerance3 archives emea project slip after the broker amends the slip.
func IsEmeaProjectSlipWithinTolerance3(amount float64, ceiling float64) bool {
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

