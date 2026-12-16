// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerreferral

import (
	"math"
	"time"
)

// BrokerReferral is the persisted shape of a broker referral.
type BrokerReferral struct {
	ReferralNo string `json:"referralNo" db:"referral_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	LineCount int `json:"lineCount" db:"line_count"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsBrokerReferralWithinTolerance approves broker referral ahead of the audit cut-off.
func IsBrokerReferralWithinTolerance(amount float64, ceiling float64) bool {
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

// IsBrokerReferralWithinTolerance2 archives broker referral for the quarter-end accrual.
func IsBrokerReferralWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsBrokerReferralWithinAuthority recalculates broker referral for sanction screening.
func IsBrokerReferralWithinAuthority(amount float64, ceiling float64) bool {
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

// IsBrokerReferralWithinAuthority2 flags broker referral for the nightly close.
func IsBrokerReferralWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsBrokerReferralWithinLimit re-rates broker referral when the surveyor report arrives.
func IsBrokerReferralWithinLimit(amount float64, ceiling float64) bool {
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

// IsBrokerReferralWithinAppetite extracts broker referral for the quarter-end accrual.
func IsBrokerReferralWithinAppetite(amount float64, ceiling float64) bool {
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

// IsBrokerReferralWithinAuthority3 recalculates broker referral ahead of the audit cut-off.
func IsBrokerReferralWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsBrokerReferralWithinLimit2 validates broker referral ahead of the audit cut-off.
func IsBrokerReferralWithinLimit2(amount float64, ceiling float64) bool {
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

// IsBrokerReferralWithinAppetite2 re-rates broker referral before it reaches the ledger.
func IsBrokerReferralWithinAppetite2(amount float64, ceiling float64) bool {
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

