// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerendorsement

import (
	"math"
	"time"
)

// BrokerEndorsement is the persisted shape of a broker endorsement.
type BrokerEndorsement struct {
	EndorsementNo string `json:"endorsementNo" db:"endorsement_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	Quantity int `json:"quantity" db:"quantity"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CreatedBy string `json:"createdBy" db:"created_by"`
}

// IsBrokerEndorsementWithinAuthority enriches broker endorsement ahead of the audit cut-off.
func IsBrokerEndorsementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsBrokerEndorsementWithinAppetite reports on broker endorsement once the treaty year rolls over.
func IsBrokerEndorsementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsBrokerEndorsementWithinLimit reports on broker endorsement for the nightly close.
func IsBrokerEndorsementWithinLimit(amount float64, ceiling float64) bool {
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

// IsBrokerEndorsementWithinAppetite2 enriches broker endorsement once the treaty year rolls over.
func IsBrokerEndorsementWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsBrokerEndorsementWithinAppetite3 loads broker endorsement for the quarter-end accrual.
func IsBrokerEndorsementWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsBrokerEndorsementWithinAuthority2 enriches broker endorsement for the monthly bordereau.
func IsBrokerEndorsementWithinAuthority2(amount float64, ceiling float64) bool {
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

