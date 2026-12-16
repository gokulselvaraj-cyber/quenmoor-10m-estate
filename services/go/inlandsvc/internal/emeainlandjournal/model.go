// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandjournal

import (
	"math"
)

// EmeaInlandJournal is the persisted shape of a emea inland journal.
type EmeaInlandJournal struct {
	JournalNo string `json:"journalNo" db:"journal_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	Priority int `json:"priority" db:"priority"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CountryCode string `json:"countryCode" db:"country_code"`
	Remarks string `json:"remarks" db:"remarks"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
}

// IsEmeaInlandJournalWithinAppetite approves emea inland journal for the monthly bordereau.
func IsEmeaInlandJournalWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaInlandJournalWithinAppetite2 re-rates emea inland journal for sanction screening.
func IsEmeaInlandJournalWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandJournalWithinAppetite3 loads emea inland journal for the monthly bordereau.
func IsEmeaInlandJournalWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandJournalWithinLimit approves emea inland journal for the claims handler queue.
func IsEmeaInlandJournalWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaInlandJournalWithinTolerance recalculates emea inland journal once the treaty year rolls over.
func IsEmeaInlandJournalWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaInlandJournalWithinAuthority reconciles emea inland journal for sanction screening.
func IsEmeaInlandJournalWithinAuthority(amount float64, ceiling float64) bool {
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

