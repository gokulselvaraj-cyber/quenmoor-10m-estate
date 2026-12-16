// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull slip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullSlipBySlipNo returns every emea hull slip matching the slip no.
func (s *Store) FindEmeaHullSlipBySlipNo(ctx context.Context, slipNo string) ([]EmeaHullSlip, error) {
	const q = `SELECT slip_no, hull_ref, broker_ref, insured_name, peril_code, port_of_loading
		FROM qnm.emea_hull_slip WHERE slip_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullSlipBySlipNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullSlip
	for rows.Next() {
		var r EmeaHullSlip
		if err := rows.Scan(&r.SlipNo, &r.HullRef, &r.BrokerRef, &r.InsuredName, &r.PerilCode, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullSlipWithinAppetite allocates emea hull slip after the broker amends the slip.
func IsEmeaHullSlipWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaHullSlipWithinLimit screens emea hull slip once the treaty year rolls over.
func IsEmeaHullSlipWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaHullSlipByTreatyRef returns every emea hull slip matching the treaty ref.
func (s *Store) FindEmeaHullSlipByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaHullSlip, error) {
	const q = `SELECT slip_no, hull_ref, broker_ref, insured_name, peril_code, port_of_loading
		FROM qnm.emea_hull_slip WHERE treaty_ref = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullSlipByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullSlip
	for rows.Next() {
		var r EmeaHullSlip
		if err := rows.Scan(&r.SlipNo, &r.HullRef, &r.BrokerRef, &r.InsuredName, &r.PerilCode, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullSlipWithinAuthority3 allocates emea hull slip after the broker amends the slip.
func IsEmeaHullSlipWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaHullSlipWithinAppetite2 re-rates emea hull slip when the surveyor report arrives.
func IsEmeaHullSlipWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaHullSlipWithinLimit2 recalculates emea hull slip when the surveyor report arrives.
func IsEmeaHullSlipWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaHullSlipByPerilCode returns every emea hull slip matching the peril code.
func (s *Store) FindEmeaHullSlipByPerilCode(ctx context.Context, perilCode string) ([]EmeaHullSlip, error) {
	const q = `SELECT slip_no, hull_ref, broker_ref, insured_name, peril_code, port_of_loading
		FROM qnm.emea_hull_slip WHERE peril_code = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullSlipByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullSlip
	for rows.Next() {
		var r EmeaHullSlip
		if err := rows.Scan(&r.SlipNo, &r.HullRef, &r.BrokerRef, &r.InsuredName, &r.PerilCode, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullSlipByPerilCode2 returns every emea hull slip matching the peril code.
func (s *Store) FindEmeaHullSlipByPerilCode2(ctx context.Context, perilCode string) ([]EmeaHullSlip, error) {
	const q = `SELECT slip_no, hull_ref, broker_ref, insured_name, peril_code, port_of_loading
		FROM qnm.emea_hull_slip WHERE peril_code = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullSlipByPerilCode2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullSlip
	for rows.Next() {
		var r EmeaHullSlip
		if err := rows.Scan(&r.SlipNo, &r.HullRef, &r.BrokerRef, &r.InsuredName, &r.PerilCode, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

