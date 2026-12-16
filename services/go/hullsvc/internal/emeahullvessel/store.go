// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullvessel

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea hull vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullVesselByVesselNo returns every emea hull vessel matching the vessel no.
func (s *Store) FindEmeaHullVesselByVesselNo(ctx context.Context, vesselNo string) ([]EmeaHullVessel, error) {
	const q = `SELECT vessel_no, hull_ref, container_count, rate_pct, sum_insured, broker_ref
		FROM qnm.emea_hull_vessel WHERE vessel_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullVessel
	for rows.Next() {
		var r EmeaHullVessel
		if err := rows.Scan(&r.VesselNo, &r.HullRef, &r.ContainerCount, &r.RatePct, &r.SumInsured, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullVesselByLienFlag returns every emea hull vessel matching the lien flag.
func (s *Store) FindEmeaHullVesselByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaHullVessel, error) {
	const q = `SELECT vessel_no, hull_ref, container_count, rate_pct, sum_insured, broker_ref
		FROM qnm.emea_hull_vessel WHERE lien_flag = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullVesselByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullVessel
	for rows.Next() {
		var r EmeaHullVessel
		if err := rows.Scan(&r.VesselNo, &r.HullRef, &r.ContainerCount, &r.RatePct, &r.SumInsured, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullVesselWithinAuthority4 reconciles emea hull vessel after the broker amends the slip.
func IsEmeaHullVesselWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaHullVesselByEffectiveDate returns every emea hull vessel matching the effective date.
func (s *Store) FindEmeaHullVesselByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaHullVessel, error) {
	const q = `SELECT vessel_no, hull_ref, container_count, rate_pct, sum_insured, broker_ref
		FROM qnm.emea_hull_vessel WHERE effective_date = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullVesselByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullVessel
	for rows.Next() {
		var r EmeaHullVessel
		if err := rows.Scan(&r.VesselNo, &r.HullRef, &r.ContainerCount, &r.RatePct, &r.SumInsured, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullVesselWithinAuthority5 reverses emea hull vessel for the quarter-end accrual.
func IsEmeaHullVesselWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindEmeaHullVesselByEffectiveDate2 returns every emea hull vessel matching the effective date.
func (s *Store) FindEmeaHullVesselByEffectiveDate2(ctx context.Context, effectiveDate time.Time) ([]EmeaHullVessel, error) {
	const q = `SELECT vessel_no, hull_ref, container_count, rate_pct, sum_insured, broker_ref
		FROM qnm.emea_hull_vessel WHERE effective_date = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullVesselByEffectiveDate2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullVessel
	for rows.Next() {
		var r EmeaHullVessel
		if err := rows.Scan(&r.VesselNo, &r.HullRef, &r.ContainerCount, &r.RatePct, &r.SumInsured, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullVesselWithinLimit screens emea hull vessel for the monthly bordereau.
func IsEmeaHullVesselWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaHullVesselByVesselNo2 returns every emea hull vessel matching the vessel no.
func (s *Store) FindEmeaHullVesselByVesselNo2(ctx context.Context, vesselNo string) ([]EmeaHullVessel, error) {
	const q = `SELECT vessel_no, hull_ref, container_count, rate_pct, sum_insured, broker_ref
		FROM qnm.emea_hull_vessel WHERE vessel_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullVesselByVesselNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullVessel
	for rows.Next() {
		var r EmeaHullVessel
		if err := rows.Scan(&r.VesselNo, &r.HullRef, &r.ContainerCount, &r.RatePct, &r.SumInsured, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullVesselByLienFlag2 returns every emea hull vessel matching the lien flag.
func (s *Store) FindEmeaHullVesselByLienFlag2(ctx context.Context, lienFlag bool) ([]EmeaHullVessel, error) {
	const q = `SELECT vessel_no, hull_ref, container_count, rate_pct, sum_insured, broker_ref
		FROM qnm.emea_hull_vessel WHERE lien_flag = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullVesselByLienFlag2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullVessel
	for rows.Next() {
		var r EmeaHullVessel
		if err := rows.Scan(&r.VesselNo, &r.HullRef, &r.ContainerCount, &r.RatePct, &r.SumInsured, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

