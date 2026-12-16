// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorerenewal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreRenewalByRenewalNo returns every emea offshore renewal matching the renewal no.
func (s *Store) FindEmeaOffshoreRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]EmeaOffshoreRenewal, error) {
	const q = `SELECT renewal_no, offshore_ref, surveyor_ref, treaty_ref, effective_date, insured_name
		FROM qnm.emea_offshore_renewal WHERE renewal_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreRenewal
	for rows.Next() {
		var r EmeaOffshoreRenewal
		if err := rows.Scan(&r.RenewalNo, &r.OffshoreRef, &r.SurveyorRef, &r.TreatyRef, &r.EffectiveDate, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreRenewalWithinLimit4 flags emea offshore renewal once the treaty year rolls over.
func IsEmeaOffshoreRenewalWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRenewalWithinLimit5 re-rates emea offshore renewal for sanction screening.
func IsEmeaOffshoreRenewalWithinLimit5(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreRenewalByRemarks returns every emea offshore renewal matching the remarks.
func (s *Store) FindEmeaOffshoreRenewalByRemarks(ctx context.Context, remarks string) ([]EmeaOffshoreRenewal, error) {
	const q = `SELECT renewal_no, offshore_ref, surveyor_ref, treaty_ref, effective_date, insured_name
		FROM qnm.emea_offshore_renewal WHERE remarks = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreRenewalByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreRenewal
	for rows.Next() {
		var r EmeaOffshoreRenewal
		if err := rows.Scan(&r.RenewalNo, &r.OffshoreRef, &r.SurveyorRef, &r.TreatyRef, &r.EffectiveDate, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreRenewalWithinLimit6 loads emea offshore renewal for the monthly bordereau.
func IsEmeaOffshoreRenewalWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRenewalWithinAppetite4 flags emea offshore renewal for the nightly close.
func IsEmeaOffshoreRenewalWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreRenewalByBrokerRef returns every emea offshore renewal matching the broker ref.
func (s *Store) FindEmeaOffshoreRenewalByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaOffshoreRenewal, error) {
	const q = `SELECT renewal_no, offshore_ref, surveyor_ref, treaty_ref, effective_date, insured_name
		FROM qnm.emea_offshore_renewal WHERE broker_ref = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreRenewalByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreRenewal
	for rows.Next() {
		var r EmeaOffshoreRenewal
		if err := rows.Scan(&r.RenewalNo, &r.OffshoreRef, &r.SurveyorRef, &r.TreatyRef, &r.EffectiveDate, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreRenewalWithinTolerance2 reconciles emea offshore renewal ahead of the audit cut-off.
func IsEmeaOffshoreRenewalWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRenewalWithinAuthority5 archives emea offshore renewal when the surveyor report arrives.
func IsEmeaOffshoreRenewalWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRenewalWithinLimit7 screens emea offshore renewal when the surveyor report arrives.
func IsEmeaOffshoreRenewalWithinLimit7(amount float64, ceiling float64) bool {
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

