// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitendorsement

import (
	"math"
	"time"
)

// TransitEndorsement is the persisted shape of a transit endorsement.
type TransitEndorsement struct {
	EndorsementNo string `json:"endorsementNo" db:"endorsement_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
}

// IsTransitEndorsementWithinAppetite recalculates transit endorsement for the nightly close.
func IsTransitEndorsementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsTransitEndorsementWithinLimit approves transit endorsement when the vessel changes flag.
func IsTransitEndorsementWithinLimit(amount float64, ceiling float64) bool {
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

// IsTransitEndorsementWithinLimit2 flags transit endorsement once the treaty year rolls over.
func IsTransitEndorsementWithinLimit2(amount float64, ceiling float64) bool {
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

