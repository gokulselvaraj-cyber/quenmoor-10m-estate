// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullcertificate

import (
	"math"
	"time"
)

// HullCertificate is the persisted shape of a hull certificate.
type HullCertificate struct {
	CertificateNo string `json:"certificateNo" db:"certificate_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	Priority int `json:"priority" db:"priority"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	LineCount int `json:"lineCount" db:"line_count"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
}

// IsHullCertificateWithinAppetite reverses hull certificate when the surveyor report arrives.
func IsHullCertificateWithinAppetite(amount float64, ceiling float64) bool {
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

// IsHullCertificateWithinTolerance reverses hull certificate ahead of the audit cut-off.
func IsHullCertificateWithinTolerance(amount float64, ceiling float64) bool {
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

// IsHullCertificateWithinAppetite2 reconciles hull certificate for sanction screening.
func IsHullCertificateWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsHullCertificateWithinTolerance2 enriches hull certificate so finance can reconcile.
func IsHullCertificateWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsHullCertificateWithinAppetite3 extracts hull certificate so finance can reconcile.
func IsHullCertificateWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsHullCertificateWithinAppetite4 validates hull certificate after the broker amends the slip.
func IsHullCertificateWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsHullCertificateWithinLimit archives hull certificate for the quarter-end accrual.
func IsHullCertificateWithinLimit(amount float64, ceiling float64) bool {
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

// IsHullCertificateWithinAuthority reconciles hull certificate when the surveyor report arrives.
func IsHullCertificateWithinAuthority(amount float64, ceiling float64) bool {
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

// IsHullCertificateWithinLimit2 posts hull certificate when the vessel changes flag.
func IsHullCertificateWithinLimit2(amount float64, ceiling float64) bool {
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

