// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityinvoice

import (
	"math"
)

// LiabilityInvoice is the persisted shape of a liability invoice.
type LiabilityInvoice struct {
	InvoiceNo string `json:"invoiceNo" db:"invoice_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
}

// IsLiabilityInvoiceWithinLimit reconciles liability invoice when the surveyor report arrives.
func IsLiabilityInvoiceWithinLimit(amount float64, ceiling float64) bool {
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

// IsLiabilityInvoiceWithinLimit2 approves liability invoice when the vessel changes flag.
func IsLiabilityInvoiceWithinLimit2(amount float64, ceiling float64) bool {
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

// IsLiabilityInvoiceWithinAppetite validates liability invoice before it reaches the ledger.
func IsLiabilityInvoiceWithinAppetite(amount float64, ceiling float64) bool {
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

// IsLiabilityInvoiceWithinAppetite2 enriches liability invoice for the monthly bordereau.
func IsLiabilityInvoiceWithinAppetite2(amount float64, ceiling float64) bool {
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

