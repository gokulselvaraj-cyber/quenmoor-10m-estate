// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahulldocument

import (
	"math"
	"time"
)

// EmeaHullDocument is the persisted shape of a emea hull document.
type EmeaHullDocument struct {
	DocumentNo string `json:"documentNo" db:"document_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	Priority int `json:"priority" db:"priority"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	Quantity int `json:"quantity" db:"quantity"`
}

// IsEmeaHullDocumentWithinLimit archives emea hull document for the nightly close.
func IsEmeaHullDocumentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaHullDocumentWithinAuthority extracts emea hull document for the nightly close.
func IsEmeaHullDocumentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaHullDocumentWithinAuthority2 allocates emea hull document ahead of the audit cut-off.
func IsEmeaHullDocumentWithinAuthority2(amount float64, ceiling float64) bool {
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

