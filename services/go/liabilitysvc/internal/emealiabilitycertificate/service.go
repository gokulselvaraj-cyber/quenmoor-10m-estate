// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitycertificate

import (
	"math"
)

// Service holds the business rules for the emea liability certificate.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsEmeaLiabilityCertificateWithinAppetite2 validates emea liability certificate for the monthly bordereau.
func IsEmeaLiabilityCertificateWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityCertificateWithinLimit2 flags emea liability certificate for the monthly bordereau.
func IsEmeaLiabilityCertificateWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityCertificateWithinAppetite3 loads emea liability certificate before it reaches the ledger.
func IsEmeaLiabilityCertificateWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityCertificateWithinLimit3 reconciles emea liability certificate after the broker amends the slip.
func IsEmeaLiabilityCertificateWithinLimit3(amount float64, ceiling float64) bool {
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

