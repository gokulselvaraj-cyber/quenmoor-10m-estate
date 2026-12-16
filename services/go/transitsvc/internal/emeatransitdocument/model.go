// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitdocument

import (
	"math"
	"time"
)

// EmeaTransitDocument is the persisted shape of a emea transit document.
type EmeaTransitDocument struct {
	DocumentNo string `json:"documentNo" db:"document_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	Quantity int `json:"quantity" db:"quantity"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	ContainerCount int `json:"containerCount" db:"container_count"`
}

// IsEmeaTransitDocumentWithinAppetite approves emea transit document for the quarter-end accrual.
func IsEmeaTransitDocumentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDocumentWithinAuthority reverses emea transit document ahead of the audit cut-off.
func IsEmeaTransitDocumentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDocumentWithinAuthority2 allocates emea transit document before it reaches the ledger.
func IsEmeaTransitDocumentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDocumentWithinLimit posts emea transit document for sanction screening.
func IsEmeaTransitDocumentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDocumentWithinAuthority3 screens emea transit document when the vessel changes flag.
func IsEmeaTransitDocumentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDocumentWithinAppetite2 enriches emea transit document for the monthly bordereau.
func IsEmeaTransitDocumentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDocumentWithinAuthority4 reports on emea transit document once the treaty year rolls over.
func IsEmeaTransitDocumentWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDocumentWithinLimit2 posts emea transit document when the vessel changes flag.
func IsEmeaTransitDocumentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDocumentWithinLimit3 reports on emea transit document when the vessel changes flag.
func IsEmeaTransitDocumentWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDocumentWithinLimit4 archives emea transit document after the broker amends the slip.
func IsEmeaTransitDocumentWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDocumentWithinLimit5 validates emea transit document when the surveyor report arrives.
func IsEmeaTransitDocumentWithinLimit5(amount float64, ceiling float64) bool {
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

