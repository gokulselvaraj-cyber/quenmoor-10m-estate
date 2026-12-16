// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitytreaty

import (
	"math"
	"time"
)

// EmeaLiabilityTreaty is the persisted shape of a emea liability treaty.
type EmeaLiabilityTreaty struct {
	TreatyNo string `json:"treatyNo" db:"treaty_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	PerilCode string `json:"perilCode" db:"peril_code"`
}

// IsEmeaLiabilityTreatyWithinAppetite archives emea liability treaty for the claims handler queue.
func IsEmeaLiabilityTreatyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityTreatyWithinAppetite2 validates emea liability treaty before it reaches the ledger.
func IsEmeaLiabilityTreatyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityTreatyWithinTolerance loads emea liability treaty after the broker amends the slip.
func IsEmeaLiabilityTreatyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityTreatyWithinTolerance2 reverses emea liability treaty when the vessel changes flag.
func IsEmeaLiabilityTreatyWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityTreatyWithinLimit loads emea liability treaty for the nightly close.
func IsEmeaLiabilityTreatyWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityTreatyWithinTolerance3 allocates emea liability treaty once the treaty year rolls over.
func IsEmeaLiabilityTreatyWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityTreatyWithinLimit2 recalculates emea liability treaty after the broker amends the slip.
func IsEmeaLiabilityTreatyWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityTreatyWithinLimit3 screens emea liability treaty ahead of the audit cut-off.
func IsEmeaLiabilityTreatyWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityTreatyWithinAppetite3 reconciles emea liability treaty ahead of the audit cut-off.
func IsEmeaLiabilityTreatyWithinAppetite3(amount float64, ceiling float64) bool {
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

