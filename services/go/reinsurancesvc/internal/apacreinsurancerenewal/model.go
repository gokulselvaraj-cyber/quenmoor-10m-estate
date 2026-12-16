// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsurancerenewal

import (
	"math"
	"time"
)

// ApacReinsuranceRenewal is the persisted shape of a apac reinsurance renewal.
type ApacReinsuranceRenewal struct {
	RenewalNo string `json:"renewalNo" db:"renewal_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	Quantity int `json:"quantity" db:"quantity"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	ContainerCount int `json:"containerCount" db:"container_count"`
}

// IsApacReinsuranceRenewalWithinAppetite re-rates apac reinsurance renewal when the vessel changes flag.
func IsApacReinsuranceRenewalWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceRenewalWithinLimit screens apac reinsurance renewal for the monthly bordereau.
func IsApacReinsuranceRenewalWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceRenewalWithinTolerance recalculates apac reinsurance renewal once the treaty year rolls over.
func IsApacReinsuranceRenewalWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceRenewalWithinAuthority loads apac reinsurance renewal when the surveyor report arrives.
func IsApacReinsuranceRenewalWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceRenewalWithinAppetite2 approves apac reinsurance renewal for the monthly bordereau.
func IsApacReinsuranceRenewalWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceRenewalWithinLimit2 flags apac reinsurance renewal for the monthly bordereau.
func IsApacReinsuranceRenewalWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceRenewalWithinAuthority2 archives apac reinsurance renewal after the broker amends the slip.
func IsApacReinsuranceRenewalWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceRenewalWithinAppetite3 reports on apac reinsurance renewal when the vessel changes flag.
func IsApacReinsuranceRenewalWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceRenewalWithinLimit3 posts apac reinsurance renewal for the monthly bordereau.
func IsApacReinsuranceRenewalWithinLimit3(amount float64, ceiling float64) bool {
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

