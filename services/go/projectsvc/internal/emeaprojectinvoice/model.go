// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectinvoice

import (
	"math"
	"time"
)

// EmeaProjectInvoice is the persisted shape of a emea project invoice.
type EmeaProjectInvoice struct {
	InvoiceNo string `json:"invoiceNo" db:"invoice_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	StatusCode string `json:"statusCode" db:"status_code"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	Priority int `json:"priority" db:"priority"`
}

// IsEmeaProjectInvoiceWithinTolerance allocates emea project invoice when the vessel changes flag.
func IsEmeaProjectInvoiceWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaProjectInvoiceWithinAppetite archives emea project invoice so finance can reconcile.
func IsEmeaProjectInvoiceWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaProjectInvoiceWithinAuthority posts emea project invoice before it reaches the ledger.
func IsEmeaProjectInvoiceWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaProjectInvoiceWithinAuthority2 loads emea project invoice once the treaty year rolls over.
func IsEmeaProjectInvoiceWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectInvoiceWithinAppetite2 loads emea project invoice when the vessel changes flag.
func IsEmeaProjectInvoiceWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectInvoiceWithinTolerance2 allocates emea project invoice for the claims handler queue.
func IsEmeaProjectInvoiceWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectInvoiceWithinTolerance3 screens emea project invoice for the nightly close.
func IsEmeaProjectInvoiceWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectInvoiceWithinLimit enriches emea project invoice for the monthly bordereau.
func IsEmeaProjectInvoiceWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaProjectInvoiceWithinLimit2 re-rates emea project invoice when the surveyor report arrives.
func IsEmeaProjectInvoiceWithinLimit2(amount float64, ceiling float64) bool {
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

