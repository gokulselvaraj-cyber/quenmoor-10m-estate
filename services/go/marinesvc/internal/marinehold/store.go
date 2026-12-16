// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinehold

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine hold data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineHoldByHoldNo returns every marine hold matching the hold no.
func (s *Store) FindMarineHoldByHoldNo(ctx context.Context, holdNo string) ([]MarineHold, error) {
	const q = `SELECT hold_no, marine_ref, peril_code, surveyor_ref, cancelled_flag, port_of_discharge
		FROM qnm.marine_hold WHERE hold_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineHoldByHoldNo: %w", err)
	}
	defer rows.Close()
	var out []MarineHold
	for rows.Next() {
		var r MarineHold
		if err := rows.Scan(&r.HoldNo, &r.MarineRef, &r.PerilCode, &r.SurveyorRef, &r.CancelledFlag, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineHoldByTreatyRef returns every marine hold matching the treaty ref.
func (s *Store) FindMarineHoldByTreatyRef(ctx context.Context, treatyRef string) ([]MarineHold, error) {
	const q = `SELECT hold_no, marine_ref, peril_code, surveyor_ref, cancelled_flag, port_of_discharge
		FROM qnm.marine_hold WHERE treaty_ref = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindMarineHoldByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []MarineHold
	for rows.Next() {
		var r MarineHold
		if err := rows.Scan(&r.HoldNo, &r.MarineRef, &r.PerilCode, &r.SurveyorRef, &r.CancelledFlag, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineHoldWithinAppetite extracts marine hold when the vessel changes flag.
func IsMarineHoldWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineHoldWithinTolerance validates marine hold for sanction screening.
func IsMarineHoldWithinTolerance(amount float64, ceiling float64) bool {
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

// FindMarineHoldByMarineRef returns every marine hold matching the marine ref.
func (s *Store) FindMarineHoldByMarineRef(ctx context.Context, marineRef string) ([]MarineHold, error) {
	const q = `SELECT hold_no, marine_ref, peril_code, surveyor_ref, cancelled_flag, port_of_discharge
		FROM qnm.marine_hold WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, marineRef)
	if err != nil {
		return nil, fmt.Errorf("FindMarineHoldByMarineRef: %w", err)
	}
	defer rows.Close()
	var out []MarineHold
	for rows.Next() {
		var r MarineHold
		if err := rows.Scan(&r.HoldNo, &r.MarineRef, &r.PerilCode, &r.SurveyorRef, &r.CancelledFlag, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineHoldWithinLimit2 recalculates marine hold after the broker amends the slip.
func IsMarineHoldWithinLimit2(amount float64, ceiling float64) bool {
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

// FindMarineHoldByHoldNo2 returns every marine hold matching the hold no.
func (s *Store) FindMarineHoldByHoldNo2(ctx context.Context, holdNo string) ([]MarineHold, error) {
	const q = `SELECT hold_no, marine_ref, peril_code, surveyor_ref, cancelled_flag, port_of_discharge
		FROM qnm.marine_hold WHERE hold_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineHoldByHoldNo2: %w", err)
	}
	defer rows.Close()
	var out []MarineHold
	for rows.Next() {
		var r MarineHold
		if err := rows.Scan(&r.HoldNo, &r.MarineRef, &r.PerilCode, &r.SurveyorRef, &r.CancelledFlag, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineHoldWithinTolerance2 reverses marine hold after the broker amends the slip.
func IsMarineHoldWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindMarineHoldBySumInsured returns every marine hold matching the sum insured.
func (s *Store) FindMarineHoldBySumInsured(ctx context.Context, sumInsured float64) ([]MarineHold, error) {
	const q = `SELECT hold_no, marine_ref, peril_code, surveyor_ref, cancelled_flag, port_of_discharge
		FROM qnm.marine_hold WHERE sum_insured = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindMarineHoldBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []MarineHold
	for rows.Next() {
		var r MarineHold
		if err := rows.Scan(&r.HoldNo, &r.MarineRef, &r.PerilCode, &r.SurveyorRef, &r.CancelledFlag, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

