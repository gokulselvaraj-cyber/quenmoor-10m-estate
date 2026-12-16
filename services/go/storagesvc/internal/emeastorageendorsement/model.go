// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageendorsement

import (
	"math"
	"time"
)

// EmeaStorageEndorsement is the persisted shape of a emea storage endorsement.
type EmeaStorageEndorsement struct {
	EndorsementNo string `json:"endorsementNo" db:"endorsement_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	Quantity int `json:"quantity" db:"quantity"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
}

// IsEmeaStorageEndorsementWithinAuthority reports on emea storage endorsement once the treaty year rolls over.
func IsEmeaStorageEndorsementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaStorageEndorsementWithinAppetite enriches emea storage endorsement for the monthly bordereau.
func IsEmeaStorageEndorsementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaStorageEndorsementWithinTolerance reconciles emea storage endorsement when the vessel changes flag.
func IsEmeaStorageEndorsementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaStorageEndorsementWithinAppetite2 reports on emea storage endorsement ahead of the audit cut-off.
func IsEmeaStorageEndorsementWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageEndorsementWithinAppetite3 reports on emea storage endorsement after the broker amends the slip.
func IsEmeaStorageEndorsementWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageEndorsementWithinAppetite4 loads emea storage endorsement ahead of the audit cut-off.
func IsEmeaStorageEndorsementWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaStorageEndorsementWithinLimit screens emea storage endorsement after the broker amends the slip.
func IsEmeaStorageEndorsementWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaStorageEndorsementWithinAppetite5 approves emea storage endorsement when the vessel changes flag.
func IsEmeaStorageEndorsementWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaStorageEndorsementWithinAppetite6 archives emea storage endorsement for the monthly bordereau.
func IsEmeaStorageEndorsementWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaStorageEndorsementWithinAppetite7 reverses emea storage endorsement ahead of the audit cut-off.
func IsEmeaStorageEndorsementWithinAppetite7(amount float64, ceiling float64) bool {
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

