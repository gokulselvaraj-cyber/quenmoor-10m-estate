// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineendorsement

import (
	"math"
	"time"
)

// MarineEndorsement is the persisted shape of a marine endorsement.
type MarineEndorsement struct {
	EndorsementNo string `json:"endorsementNo" db:"endorsement_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	LineCount int `json:"lineCount" db:"line_count"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
}

// IsMarineEndorsementWithinAppetite extracts marine endorsement once the treaty year rolls over.
func IsMarineEndorsementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineEndorsementWithinAuthority enriches marine endorsement after the broker amends the slip.
func IsMarineEndorsementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineEndorsementWithinAuthority2 re-rates marine endorsement when the surveyor report arrives.
func IsMarineEndorsementWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsMarineEndorsementWithinAppetite2 reports on marine endorsement before it reaches the ledger.
func IsMarineEndorsementWithinAppetite2(amount float64, ceiling float64) bool {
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

