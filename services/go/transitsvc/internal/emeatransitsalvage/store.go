// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitsalvage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit salvage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitSalvageBySalvageNo returns every emea transit salvage matching the salvage no.
func (s *Store) FindEmeaTransitSalvageBySalvageNo(ctx context.Context, salvageNo string) ([]EmeaTransitSalvage, error) {
	const q = `SELECT salvage_no, transit_ref, insured_name, surveyor_ref, cancelled_flag, broker_ref
		FROM qnm.emea_transit_salvage WHERE salvage_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitSalvageBySalvageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitSalvage
	for rows.Next() {
		var r EmeaTransitSalvage
		if err := rows.Scan(&r.SalvageNo, &r.TransitRef, &r.InsuredName, &r.SurveyorRef, &r.CancelledFlag, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitSalvageByPerilCode returns every emea transit salvage matching the peril code.
func (s *Store) FindEmeaTransitSalvageByPerilCode(ctx context.Context, perilCode string) ([]EmeaTransitSalvage, error) {
	const q = `SELECT salvage_no, transit_ref, insured_name, surveyor_ref, cancelled_flag, broker_ref
		FROM qnm.emea_transit_salvage WHERE peril_code = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitSalvageByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitSalvage
	for rows.Next() {
		var r EmeaTransitSalvage
		if err := rows.Scan(&r.SalvageNo, &r.TransitRef, &r.InsuredName, &r.SurveyorRef, &r.CancelledFlag, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitSalvageWithinAuthority3 extracts emea transit salvage when the vessel changes flag.
func IsEmeaTransitSalvageWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaTransitSalvageByTransitRef returns every emea transit salvage matching the transit ref.
func (s *Store) FindEmeaTransitSalvageByTransitRef(ctx context.Context, transitRef string) ([]EmeaTransitSalvage, error) {
	const q = `SELECT salvage_no, transit_ref, insured_name, surveyor_ref, cancelled_flag, broker_ref
		FROM qnm.emea_transit_salvage WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitSalvageByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitSalvage
	for rows.Next() {
		var r EmeaTransitSalvage
		if err := rows.Scan(&r.SalvageNo, &r.TransitRef, &r.InsuredName, &r.SurveyorRef, &r.CancelledFlag, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitSalvageByTransitRef2 returns every emea transit salvage matching the transit ref.
func (s *Store) FindEmeaTransitSalvageByTransitRef2(ctx context.Context, transitRef string) ([]EmeaTransitSalvage, error) {
	const q = `SELECT salvage_no, transit_ref, insured_name, surveyor_ref, cancelled_flag, broker_ref
		FROM qnm.emea_transit_salvage WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitSalvageByTransitRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitSalvage
	for rows.Next() {
		var r EmeaTransitSalvage
		if err := rows.Scan(&r.SalvageNo, &r.TransitRef, &r.InsuredName, &r.SurveyorRef, &r.CancelledFlag, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitSalvageWithinAppetite validates emea transit salvage once the treaty year rolls over.
func IsEmeaTransitSalvageWithinAppetite(amount float64, ceiling float64) bool {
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

// FindEmeaTransitSalvageBySurveyorRef returns every emea transit salvage matching the surveyor ref.
func (s *Store) FindEmeaTransitSalvageBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaTransitSalvage, error) {
	const q = `SELECT salvage_no, transit_ref, insured_name, surveyor_ref, cancelled_flag, broker_ref
		FROM qnm.emea_transit_salvage WHERE surveyor_ref = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitSalvageBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitSalvage
	for rows.Next() {
		var r EmeaTransitSalvage
		if err := rows.Scan(&r.SalvageNo, &r.TransitRef, &r.InsuredName, &r.SurveyorRef, &r.CancelledFlag, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitSalvageWithinLimit4 flags emea transit salvage so finance can reconcile.
func IsEmeaTransitSalvageWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSalvageWithinAuthority4 posts emea transit salvage once the treaty year rolls over.
func IsEmeaTransitSalvageWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaTransitSalvageByInsuredName returns every emea transit salvage matching the insured name.
func (s *Store) FindEmeaTransitSalvageByInsuredName(ctx context.Context, insuredName string) ([]EmeaTransitSalvage, error) {
	const q = `SELECT salvage_no, transit_ref, insured_name, surveyor_ref, cancelled_flag, broker_ref
		FROM qnm.emea_transit_salvage WHERE insured_name = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitSalvageByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitSalvage
	for rows.Next() {
		var r EmeaTransitSalvage
		if err := rows.Scan(&r.SalvageNo, &r.TransitRef, &r.InsuredName, &r.SurveyorRef, &r.CancelledFlag, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

