// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitwarranty

import (
	"math"
	"time"
)

// TransitWarranty is the persisted shape of a transit warranty.
type TransitWarranty struct {
	WarrantyNo string `json:"warrantyNo" db:"warranty_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	Quantity int `json:"quantity" db:"quantity"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	LineCount int `json:"lineCount" db:"line_count"`
	StatusCode string `json:"statusCode" db:"status_code"`
	PerilCode string `json:"perilCode" db:"peril_code"`
}

// IsTransitWarrantyWithinAppetite reverses transit warranty when the surveyor report arrives.
func IsTransitWarrantyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsTransitWarrantyWithinLimit reverses transit warranty for the quarter-end accrual.
func IsTransitWarrantyWithinLimit(amount float64, ceiling float64) bool {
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

// IsTransitWarrantyWithinAuthority enriches transit warranty for the nightly close.
func IsTransitWarrantyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsTransitWarrantyWithinTolerance flags transit warranty so finance can reconcile.
func IsTransitWarrantyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsTransitWarrantyWithinAuthority2 enriches transit warranty once the treaty year rolls over.
func IsTransitWarrantyWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsTransitWarrantyWithinTolerance2 reports on transit warranty for sanction screening.
func IsTransitWarrantyWithinTolerance2(amount float64, ceiling float64) bool {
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

