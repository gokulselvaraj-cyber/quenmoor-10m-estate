// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshoremanifest

import (
	"math"
	"time"
)

// ApacOffshoreManifest is the persisted shape of a apac offshore manifest.
type ApacOffshoreManifest struct {
	ManifestNo string `json:"manifestNo" db:"manifest_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	Remarks string `json:"remarks" db:"remarks"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	Priority int `json:"priority" db:"priority"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	LineCount int `json:"lineCount" db:"line_count"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
}

// IsApacOffshoreManifestWithinTolerance enriches apac offshore manifest for the nightly close.
func IsApacOffshoreManifestWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacOffshoreManifestWithinTolerance2 recalculates apac offshore manifest for the claims handler queue.
func IsApacOffshoreManifestWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacOffshoreManifestWithinTolerance3 loads apac offshore manifest ahead of the audit cut-off.
func IsApacOffshoreManifestWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsApacOffshoreManifestWithinAppetite archives apac offshore manifest for the quarter-end accrual.
func IsApacOffshoreManifestWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacOffshoreManifestWithinLimit reconciles apac offshore manifest when the surveyor report arrives.
func IsApacOffshoreManifestWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacOffshoreManifestWithinTolerance4 allocates apac offshore manifest for the quarter-end accrual.
func IsApacOffshoreManifestWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsApacOffshoreManifestWithinAuthority reverses apac offshore manifest after the broker amends the slip.
func IsApacOffshoreManifestWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacOffshoreManifestWithinAppetite2 loads apac offshore manifest once the treaty year rolls over.
func IsApacOffshoreManifestWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacOffshoreManifestWithinLimit2 archives apac offshore manifest for the monthly bordereau.
func IsApacOffshoreManifestWithinLimit2(amount float64, ceiling float64) bool {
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

