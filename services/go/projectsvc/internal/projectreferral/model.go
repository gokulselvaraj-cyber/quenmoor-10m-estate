// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectreferral

import (
	"math"
	"time"
)

// ProjectReferral is the persisted shape of a project referral.
type ProjectReferral struct {
	ReferralNo string `json:"referralNo" db:"referral_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
}

// IsProjectReferralWithinLimit validates project referral once the treaty year rolls over.
func IsProjectReferralWithinLimit(amount float64, ceiling float64) bool {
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

// IsProjectReferralWithinTolerance extracts project referral for the nightly close.
func IsProjectReferralWithinTolerance(amount float64, ceiling float64) bool {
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

// IsProjectReferralWithinLimit2 approves project referral so finance can reconcile.
func IsProjectReferralWithinLimit2(amount float64, ceiling float64) bool {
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

// IsProjectReferralWithinAppetite enriches project referral before it reaches the ledger.
func IsProjectReferralWithinAppetite(amount float64, ceiling float64) bool {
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

// IsProjectReferralWithinLimit3 validates project referral before it reaches the ledger.
func IsProjectReferralWithinLimit3(amount float64, ceiling float64) bool {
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

// IsProjectReferralWithinAppetite2 approves project referral when the surveyor report arrives.
func IsProjectReferralWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsProjectReferralWithinAppetite3 enriches project referral for sanction screening.
func IsProjectReferralWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsProjectReferralWithinLimit4 reconciles project referral ahead of the audit cut-off.
func IsProjectReferralWithinLimit4(amount float64, ceiling float64) bool {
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

// IsProjectReferralWithinAppetite4 reports on project referral for the monthly bordereau.
func IsProjectReferralWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsProjectReferralWithinAuthority posts project referral once the treaty year rolls over.
func IsProjectReferralWithinAuthority(amount float64, ceiling float64) bool {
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

