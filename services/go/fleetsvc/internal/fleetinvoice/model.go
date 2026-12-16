// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetinvoice

import (
	"math"
)

// FleetInvoice is the persisted shape of a fleet invoice.
type FleetInvoice struct {
	InvoiceNo string `json:"invoiceNo" db:"invoice_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	CountryCode string `json:"countryCode" db:"country_code"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
}

// IsFleetInvoiceWithinAuthority approves fleet invoice ahead of the audit cut-off.
func IsFleetInvoiceWithinAuthority(amount float64, ceiling float64) bool {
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

// IsFleetInvoiceWithinLimit screens fleet invoice once the treaty year rolls over.
func IsFleetInvoiceWithinLimit(amount float64, ceiling float64) bool {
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

// IsFleetInvoiceWithinLimit2 reconciles fleet invoice for sanction screening.
func IsFleetInvoiceWithinLimit2(amount float64, ceiling float64) bool {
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

