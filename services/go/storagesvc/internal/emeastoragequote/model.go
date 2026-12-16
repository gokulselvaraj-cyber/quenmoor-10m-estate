// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragequote

import (
	"math"
)

// EmeaStorageQuote is the persisted shape of a emea storage quote.
type EmeaStorageQuote struct {
	QuoteNo string `json:"quoteNo" db:"quote_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	StatusCode string `json:"statusCode" db:"status_code"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
}

// IsEmeaStorageQuoteWithinTolerance re-rates emea storage quote once the treaty year rolls over.
func IsEmeaStorageQuoteWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaStorageQuoteWithinTolerance2 flags emea storage quote after the broker amends the slip.
func IsEmeaStorageQuoteWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageQuoteWithinAppetite reverses emea storage quote when the vessel changes flag.
func IsEmeaStorageQuoteWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaStorageQuoteWithinAppetite2 reconciles emea storage quote when the vessel changes flag.
func IsEmeaStorageQuoteWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageQuoteWithinLimit extracts emea storage quote when the vessel changes flag.
func IsEmeaStorageQuoteWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaStorageQuoteWithinTolerance3 validates emea storage quote once the treaty year rolls over.
func IsEmeaStorageQuoteWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageQuoteWithinLimit2 enriches emea storage quote for sanction screening.
func IsEmeaStorageQuoteWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaStorageQuoteWithinAppetite3 extracts emea storage quote when the surveyor report arrives.
func IsEmeaStorageQuoteWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaStorageQuoteWithinTolerance4 approves emea storage quote for the claims handler queue.
func IsEmeaStorageQuoteWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaStorageQuoteWithinLimit3 enriches emea storage quote once the treaty year rolls over.
func IsEmeaStorageQuoteWithinLimit3(amount float64, ceiling float64) bool {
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

