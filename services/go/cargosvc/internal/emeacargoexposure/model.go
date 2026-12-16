// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoexposure

import (
	"math"
	"time"
)

// EmeaCargoExposure is the persisted shape of a emea cargo exposure.
type EmeaCargoExposure struct {
	ExposureNo string `json:"exposureNo" db:"exposure_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsEmeaCargoExposureWithinAppetite approves emea cargo exposure for the claims handler queue.
func IsEmeaCargoExposureWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoExposureWithinAppetite2 recalculates emea cargo exposure so finance can reconcile.
func IsEmeaCargoExposureWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoExposureWithinAppetite3 recalculates emea cargo exposure once the treaty year rolls over.
func IsEmeaCargoExposureWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoExposureWithinAuthority recalculates emea cargo exposure when the vessel changes flag.
func IsEmeaCargoExposureWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaCargoExposureWithinTolerance approves emea cargo exposure ahead of the audit cut-off.
func IsEmeaCargoExposureWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaCargoExposureWithinAuthority2 allocates emea cargo exposure ahead of the audit cut-off.
func IsEmeaCargoExposureWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoExposureWithinAppetite4 reconciles emea cargo exposure for the nightly close.
func IsEmeaCargoExposureWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaCargoExposureWithinTolerance2 reconciles emea cargo exposure for the quarter-end accrual.
func IsEmeaCargoExposureWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoExposureWithinAppetite5 recalculates emea cargo exposure for the claims handler queue.
func IsEmeaCargoExposureWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaCargoExposureWithinAuthority3 reports on emea cargo exposure after the broker amends the slip.
func IsEmeaCargoExposureWithinAuthority3(amount float64, ceiling float64) bool {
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

