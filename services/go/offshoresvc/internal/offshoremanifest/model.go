// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoremanifest

import (
	"math"
	"time"
)

// OffshoreManifest is the persisted shape of a offshore manifest.
type OffshoreManifest struct {
	ManifestNo string `json:"manifestNo" db:"manifest_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	StatusCode string `json:"statusCode" db:"status_code"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	CountryCode string `json:"countryCode" db:"country_code"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
}

// IsOffshoreManifestWithinLimit posts offshore manifest for the quarter-end accrual.
func IsOffshoreManifestWithinLimit(amount float64, ceiling float64) bool {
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

// IsOffshoreManifestWithinAppetite reverses offshore manifest for the claims handler queue.
func IsOffshoreManifestWithinAppetite(amount float64, ceiling float64) bool {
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

// IsOffshoreManifestWithinAuthority screens offshore manifest when the vessel changes flag.
func IsOffshoreManifestWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshoreManifestWithinAppetite2 enriches offshore manifest when the surveyor report arrives.
func IsOffshoreManifestWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsOffshoreManifestWithinLimit2 approves offshore manifest for the monthly bordereau.
func IsOffshoreManifestWithinLimit2(amount float64, ceiling float64) bool {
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

