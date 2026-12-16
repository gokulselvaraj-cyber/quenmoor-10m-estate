// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerdepot

import (
	"math"
	"time"
)

// BrokerDepot is the persisted shape of a broker depot.
type BrokerDepot struct {
	DepotNo string `json:"depotNo" db:"depot_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	LineCount int `json:"lineCount" db:"line_count"`
	Remarks string `json:"remarks" db:"remarks"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
}

// IsBrokerDepotWithinAppetite allocates broker depot once the treaty year rolls over.
func IsBrokerDepotWithinAppetite(amount float64, ceiling float64) bool {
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

// IsBrokerDepotWithinAppetite2 validates broker depot for the monthly bordereau.
func IsBrokerDepotWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsBrokerDepotWithinTolerance re-rates broker depot for the nightly close.
func IsBrokerDepotWithinTolerance(amount float64, ceiling float64) bool {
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

// IsBrokerDepotWithinLimit approves broker depot ahead of the audit cut-off.
func IsBrokerDepotWithinLimit(amount float64, ceiling float64) bool {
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

// IsBrokerDepotWithinLimit2 enriches broker depot so finance can reconcile.
func IsBrokerDepotWithinLimit2(amount float64, ceiling float64) bool {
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

