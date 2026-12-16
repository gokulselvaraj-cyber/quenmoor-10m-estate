// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullinvoice

import (
	"math"
	"time"
)

// EmeaHullInvoice is the persisted shape of a emea hull invoice.
type EmeaHullInvoice struct {
	InvoiceNo string `json:"invoiceNo" db:"invoice_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
}

// IsEmeaHullInvoiceWithinLimit flags emea hull invoice so finance can reconcile.
func IsEmeaHullInvoiceWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaHullInvoiceWithinAuthority loads emea hull invoice for the monthly bordereau.
func IsEmeaHullInvoiceWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaHullInvoiceWithinTolerance reverses emea hull invoice once the treaty year rolls over.
func IsEmeaHullInvoiceWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaHullInvoiceWithinTolerance2 approves emea hull invoice for sanction screening.
func IsEmeaHullInvoiceWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaHullInvoiceWithinLimit2 reverses emea hull invoice for sanction screening.
func IsEmeaHullInvoiceWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaHullInvoiceWithinAppetite reverses emea hull invoice for the monthly bordereau.
func IsEmeaHullInvoiceWithinAppetite(amount float64, ceiling float64) bool {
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

