// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityreferral

import (
	"math"
	"time"
)

// LiabilityReferral is the persisted shape of a liability referral.
type LiabilityReferral struct {
	ReferralNo string `json:"referralNo" db:"referral_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	Quantity int `json:"quantity" db:"quantity"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
}

// IsLiabilityReferralWithinAppetite allocates liability referral for the nightly close.
func IsLiabilityReferralWithinAppetite(amount float64, ceiling float64) bool {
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

// IsLiabilityReferralWithinAppetite2 archives liability referral once the treaty year rolls over.
func IsLiabilityReferralWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsLiabilityReferralWithinAuthority screens liability referral when the vessel changes flag.
func IsLiabilityReferralWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilityReferralWithinAppetite3 validates liability referral when the vessel changes flag.
func IsLiabilityReferralWithinAppetite3(amount float64, ceiling float64) bool {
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

