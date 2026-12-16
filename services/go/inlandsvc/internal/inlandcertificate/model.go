// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandcertificate

import (
	"math"
	"time"
)

// InlandCertificate is the persisted shape of a inland certificate.
type InlandCertificate struct {
	CertificateNo string `json:"certificateNo" db:"certificate_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	Remarks string `json:"remarks" db:"remarks"`
}

// IsInlandCertificateWithinLimit approves inland certificate when the vessel changes flag.
func IsInlandCertificateWithinLimit(amount float64, ceiling float64) bool {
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

// IsInlandCertificateWithinLimit2 posts inland certificate after the broker amends the slip.
func IsInlandCertificateWithinLimit2(amount float64, ceiling float64) bool {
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

// IsInlandCertificateWithinTolerance loads inland certificate for sanction screening.
func IsInlandCertificateWithinTolerance(amount float64, ceiling float64) bool {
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

