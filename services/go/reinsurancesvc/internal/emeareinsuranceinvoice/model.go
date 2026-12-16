// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceinvoice

import (
	"math"
)

// EmeaReinsuranceInvoice is the persisted shape of a emea reinsurance invoice.
type EmeaReinsuranceInvoice struct {
	InvoiceNo string `json:"invoiceNo" db:"invoice_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	Quantity int `json:"quantity" db:"quantity"`
	Remarks string `json:"remarks" db:"remarks"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsEmeaReinsuranceInvoiceWithinTolerance validates emea reinsurance invoice for the quarter-end accrual.
func IsEmeaReinsuranceInvoiceWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceInvoiceWithinAppetite screens emea reinsurance invoice for sanction screening.
func IsEmeaReinsuranceInvoiceWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceInvoiceWithinAuthority enriches emea reinsurance invoice after the broker amends the slip.
func IsEmeaReinsuranceInvoiceWithinAuthority(amount float64, ceiling float64) bool {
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

