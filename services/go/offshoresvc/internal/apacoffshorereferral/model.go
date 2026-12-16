// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshorereferral

import (
	"math"
	"time"
)

// ApacOffshoreReferral is the persisted shape of a apac offshore referral.
type ApacOffshoreReferral struct {
	ReferralNo string `json:"referralNo" db:"referral_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	StatusCode string `json:"statusCode" db:"status_code"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	Priority int `json:"priority" db:"priority"`
}

// IsApacOffshoreReferralWithinAppetite loads apac offshore referral ahead of the audit cut-off.
func IsApacOffshoreReferralWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacOffshoreReferralWithinAppetite2 loads apac offshore referral for the monthly bordereau.
func IsApacOffshoreReferralWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacOffshoreReferralWithinLimit re-rates apac offshore referral for the monthly bordereau.
func IsApacOffshoreReferralWithinLimit(amount float64, ceiling float64) bool {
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

