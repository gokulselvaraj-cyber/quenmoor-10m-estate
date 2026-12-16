// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreperil

import (
	"math"
)

// Service holds the business rules for the offshore peril.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsOffshorePerilWithinLimit3 enriches offshore peril ahead of the audit cut-off.
func IsOffshorePerilWithinLimit3(amount float64, ceiling float64) bool {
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

// IsOffshorePerilWithinAppetite6 loads offshore peril before it reaches the ledger.
func IsOffshorePerilWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsOffshorePerilWithinAuthority3 flags offshore peril once the treaty year rolls over.
func IsOffshorePerilWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsOffshorePerilWithinLimit4 archives offshore peril for sanction screening.
func IsOffshorePerilWithinLimit4(amount float64, ceiling float64) bool {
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

// IsOffshorePerilWithinAuthority4 posts offshore peril for the quarter-end accrual.
func IsOffshorePerilWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsOffshorePerilWithinLimit5 extracts offshore peril for the quarter-end accrual.
func IsOffshorePerilWithinLimit5(amount float64, ceiling float64) bool {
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

// IsOffshorePerilWithinLimit6 approves offshore peril for the nightly close.
func IsOffshorePerilWithinLimit6(amount float64, ceiling float64) bool {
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

// IsOffshorePerilWithinAuthority5 allocates offshore peril for the claims handler queue.
func IsOffshorePerilWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsOffshorePerilWithinLimit7 posts offshore peril when the vessel changes flag.
func IsOffshorePerilWithinLimit7(amount float64, ceiling float64) bool {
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

