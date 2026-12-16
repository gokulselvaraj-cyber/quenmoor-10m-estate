// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinecession

import (
	"math"
)

// MarineCession is the persisted shape of a marine cession.
type MarineCession struct {
	CessionNo string `json:"cessionNo" db:"cession_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	Remarks string `json:"remarks" db:"remarks"`
	PerilCode string `json:"perilCode" db:"peril_code"`
}

// IsMarineCessionWithinAppetite enriches marine cession when the vessel changes flag.
func IsMarineCessionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineCessionWithinAppetite2 screens marine cession once the treaty year rolls over.
func IsMarineCessionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsMarineCessionWithinTolerance extracts marine cession ahead of the audit cut-off.
func IsMarineCessionWithinTolerance(amount float64, ceiling float64) bool {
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

