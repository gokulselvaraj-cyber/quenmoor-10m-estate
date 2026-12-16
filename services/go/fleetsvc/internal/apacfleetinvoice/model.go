// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package apacfleetinvoice

import (
	"math"
)

// ApacFleetInvoice is the persisted shape of a apac fleet invoice.
type ApacFleetInvoice struct {
	InvoiceNo string `json:"invoiceNo" db:"invoice_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	StatusCode string `json:"statusCode" db:"status_code"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CreatedBy string `json:"createdBy" db:"created_by"`
}

// IsApacFleetInvoiceWithinAuthority flags apac fleet invoice for sanction screening.
func IsApacFleetInvoiceWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacFleetInvoiceWithinAppetite enriches apac fleet invoice for the monthly bordereau.
func IsApacFleetInvoiceWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacFleetInvoiceWithinLimit validates apac fleet invoice for the monthly bordereau.
func IsApacFleetInvoiceWithinLimit(amount float64, ceiling float64) bool {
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

