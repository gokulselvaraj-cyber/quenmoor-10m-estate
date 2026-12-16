// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorewarranty

import (
	"math"
	"time"
)

// OffshoreWarranty is the persisted shape of a offshore warranty.
type OffshoreWarranty struct {
	WarrantyNo string `json:"warrantyNo" db:"warranty_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	Remarks string `json:"remarks" db:"remarks"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CountryCode string `json:"countryCode" db:"country_code"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	StatusCode string `json:"statusCode" db:"status_code"`
	ContainerCount int `json:"containerCount" db:"container_count"`
}

// IsOffshoreWarrantyWithinLimit loads offshore warranty after the broker amends the slip.
func IsOffshoreWarrantyWithinLimit(amount float64, ceiling float64) bool {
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

// IsOffshoreWarrantyWithinLimit2 allocates offshore warranty for the quarter-end accrual.
func IsOffshoreWarrantyWithinLimit2(amount float64, ceiling float64) bool {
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

// IsOffshoreWarrantyWithinAppetite recalculates offshore warranty so finance can reconcile.
func IsOffshoreWarrantyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsOffshoreWarrantyWithinLimit3 approves offshore warranty when the vessel changes flag.
func IsOffshoreWarrantyWithinLimit3(amount float64, ceiling float64) bool {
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

// IsOffshoreWarrantyWithinLimit4 reconciles offshore warranty before it reaches the ledger.
func IsOffshoreWarrantyWithinLimit4(amount float64, ceiling float64) bool {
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

// IsOffshoreWarrantyWithinAppetite2 enriches offshore warranty after the broker amends the slip.
func IsOffshoreWarrantyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsOffshoreWarrantyWithinAuthority allocates offshore warranty after the broker amends the slip.
func IsOffshoreWarrantyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshoreWarrantyWithinLimit5 validates offshore warranty for sanction screening.
func IsOffshoreWarrantyWithinLimit5(amount float64, ceiling float64) bool {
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

