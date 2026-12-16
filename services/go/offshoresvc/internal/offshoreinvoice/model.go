// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreinvoice

import (
	"math"
)

// OffshoreInvoice is the persisted shape of a offshore invoice.
type OffshoreInvoice struct {
	InvoiceNo string `json:"invoiceNo" db:"invoice_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	Priority int `json:"priority" db:"priority"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	VesselName string `json:"vesselName" db:"vessel_name"`
}

// IsOffshoreInvoiceWithinTolerance allocates offshore invoice ahead of the audit cut-off.
func IsOffshoreInvoiceWithinTolerance(amount float64, ceiling float64) bool {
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

// IsOffshoreInvoiceWithinLimit allocates offshore invoice before it reaches the ledger.
func IsOffshoreInvoiceWithinLimit(amount float64, ceiling float64) bool {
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

// IsOffshoreInvoiceWithinLimit2 screens offshore invoice for sanction screening.
func IsOffshoreInvoiceWithinLimit2(amount float64, ceiling float64) bool {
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

// IsOffshoreInvoiceWithinTolerance2 reconciles offshore invoice so finance can reconcile.
func IsOffshoreInvoiceWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsOffshoreInvoiceWithinLimit3 enriches offshore invoice for the nightly close.
func IsOffshoreInvoiceWithinLimit3(amount float64, ceiling float64) bool {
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

// IsOffshoreInvoiceWithinTolerance3 allocates offshore invoice so finance can reconcile.
func IsOffshoreInvoiceWithinTolerance3(amount float64, ceiling float64) bool {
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

