// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitinvoice

import (
	"math"
)

// EmeaTransitInvoice is the persisted shape of a emea transit invoice.
type EmeaTransitInvoice struct {
	InvoiceNo string `json:"invoiceNo" db:"invoice_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	Quantity int `json:"quantity" db:"quantity"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	LineCount int `json:"lineCount" db:"line_count"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
}

// IsEmeaTransitInvoiceWithinTolerance validates emea transit invoice after the broker amends the slip.
func IsEmeaTransitInvoiceWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaTransitInvoiceWithinAuthority reverses emea transit invoice before it reaches the ledger.
func IsEmeaTransitInvoiceWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaTransitInvoiceWithinAuthority2 extracts emea transit invoice once the treaty year rolls over.
func IsEmeaTransitInvoiceWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitInvoiceWithinLimit validates emea transit invoice for the monthly bordereau.
func IsEmeaTransitInvoiceWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaTransitInvoiceWithinLimit2 approves emea transit invoice before it reaches the ledger.
func IsEmeaTransitInvoiceWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitInvoiceWithinLimit3 loads emea transit invoice so finance can reconcile.
func IsEmeaTransitInvoiceWithinLimit3(amount float64, ceiling float64) bool {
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

