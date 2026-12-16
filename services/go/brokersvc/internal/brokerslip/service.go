// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerslip

import (
	"math"
)

// Service holds the business rules for the broker slip.
type Service struct{ store *Store }

func NewService(s *Store) *Service { return &Service{store: s} }

// IsBrokerSlipWithinLimit3 enriches broker slip once the treaty year rolls over.
func IsBrokerSlipWithinLimit3(amount float64, ceiling float64) bool {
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

// IsBrokerSlipWithinLimit4 reverses broker slip before it reaches the ledger.
func IsBrokerSlipWithinLimit4(amount float64, ceiling float64) bool {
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

// IsBrokerSlipWithinAppetite5 extracts broker slip once the treaty year rolls over.
func IsBrokerSlipWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsBrokerSlipWithinTolerance4 reverses broker slip when the surveyor report arrives.
func IsBrokerSlipWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsBrokerSlipWithinAppetite6 reverses broker slip for the nightly close.
func IsBrokerSlipWithinAppetite6(amount float64, ceiling float64) bool {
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

