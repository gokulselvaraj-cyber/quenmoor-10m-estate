// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancereferral

import (
	"math"
	"time"
)

// ReinsuranceReferral is the persisted shape of a reinsurance referral.
type ReinsuranceReferral struct {
	ReferralNo string `json:"referralNo" db:"referral_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	StatusCode string `json:"statusCode" db:"status_code"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	LineCount int `json:"lineCount" db:"line_count"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
}

// IsReinsuranceReferralWithinLimit approves reinsurance referral for the monthly bordereau.
func IsReinsuranceReferralWithinLimit(amount float64, ceiling float64) bool {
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

// IsReinsuranceReferralWithinAppetite archives reinsurance referral so finance can reconcile.
func IsReinsuranceReferralWithinAppetite(amount float64, ceiling float64) bool {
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

// IsReinsuranceReferralWithinTolerance re-rates reinsurance referral when the vessel changes flag.
func IsReinsuranceReferralWithinTolerance(amount float64, ceiling float64) bool {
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

// IsReinsuranceReferralWithinTolerance2 recalculates reinsurance referral when the surveyor report arrives.
func IsReinsuranceReferralWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsReinsuranceReferralWithinAppetite2 validates reinsurance referral before it reaches the ledger.
func IsReinsuranceReferralWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsReinsuranceReferralWithinAppetite3 extracts reinsurance referral before it reaches the ledger.
func IsReinsuranceReferralWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsReinsuranceReferralWithinAuthority loads reinsurance referral for the nightly close.
func IsReinsuranceReferralWithinAuthority(amount float64, ceiling float64) bool {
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

// IsReinsuranceReferralWithinTolerance3 posts reinsurance referral for the quarter-end accrual.
func IsReinsuranceReferralWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsReinsuranceReferralWithinLimit2 reverses reinsurance referral before it reaches the ledger.
func IsReinsuranceReferralWithinLimit2(amount float64, ceiling float64) bool {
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

