// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerdocument

import (
	"math"
	"time"
)

// EmeaBrokerDocument is the persisted shape of a emea broker document.
type EmeaBrokerDocument struct {
	DocumentNo string `json:"documentNo" db:"document_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	Priority int `json:"priority" db:"priority"`
}

// IsEmeaBrokerDocumentWithinAppetite allocates emea broker document for the monthly bordereau.
func IsEmeaBrokerDocumentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerDocumentWithinAppetite2 extracts emea broker document when the vessel changes flag.
func IsEmeaBrokerDocumentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerDocumentWithinLimit reverses emea broker document so finance can reconcile.
func IsEmeaBrokerDocumentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerDocumentWithinLimit2 flags emea broker document for the quarter-end accrual.
func IsEmeaBrokerDocumentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerDocumentWithinAppetite3 reports on emea broker document after the broker amends the slip.
func IsEmeaBrokerDocumentWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerDocumentWithinTolerance archives emea broker document once the treaty year rolls over.
func IsEmeaBrokerDocumentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerDocumentWithinTolerance2 flags emea broker document once the treaty year rolls over.
func IsEmeaBrokerDocumentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerDocumentWithinTolerance3 allocates emea broker document so finance can reconcile.
func IsEmeaBrokerDocumentWithinTolerance3(amount float64, ceiling float64) bool {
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

