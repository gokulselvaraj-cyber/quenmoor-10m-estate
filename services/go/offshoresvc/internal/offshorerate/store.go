// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorerate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads offshore rate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreRateByRateNo returns every offshore rate matching the rate no.
func (s *Store) FindOffshoreRateByRateNo(ctx context.Context, rateNo string) ([]OffshoreRate, error) {
	const q = `SELECT rate_no, offshore_ref, container_count, surveyor_ref, priority, vessel_name
		FROM qnm.offshore_rate WHERE rate_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreRateByRateNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreRate
	for rows.Next() {
		var r OffshoreRate
		if err := rows.Scan(&r.RateNo, &r.OffshoreRef, &r.ContainerCount, &r.SurveyorRef, &r.Priority, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreRateByVesselName returns every offshore rate matching the vessel name.
func (s *Store) FindOffshoreRateByVesselName(ctx context.Context, vesselName string) ([]OffshoreRate, error) {
	const q = `SELECT rate_no, offshore_ref, container_count, surveyor_ref, priority, vessel_name
		FROM qnm.offshore_rate WHERE vessel_name = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreRateByVesselName: %w", err)
	}
	defer rows.Close()
	var out []OffshoreRate
	for rows.Next() {
		var r OffshoreRate
		if err := rows.Scan(&r.RateNo, &r.OffshoreRef, &r.ContainerCount, &r.SurveyorRef, &r.Priority, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreRateWithinLimit2 validates offshore rate once the treaty year rolls over.
func IsOffshoreRateWithinLimit2(amount float64, ceiling float64) bool {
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

// IsOffshoreRateWithinAuthority3 re-rates offshore rate ahead of the audit cut-off.
func IsOffshoreRateWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindOffshoreRateByEffectiveDate returns every offshore rate matching the effective date.
func (s *Store) FindOffshoreRateByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]OffshoreRate, error) {
	const q = `SELECT rate_no, offshore_ref, container_count, surveyor_ref, priority, vessel_name
		FROM qnm.offshore_rate WHERE effective_date = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreRateByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []OffshoreRate
	for rows.Next() {
		var r OffshoreRate
		if err := rows.Scan(&r.RateNo, &r.OffshoreRef, &r.ContainerCount, &r.SurveyorRef, &r.Priority, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreRateByContainerCount returns every offshore rate matching the container count.
func (s *Store) FindOffshoreRateByContainerCount(ctx context.Context, containerCount int) ([]OffshoreRate, error) {
	const q = `SELECT rate_no, offshore_ref, container_count, surveyor_ref, priority, vessel_name
		FROM qnm.offshore_rate WHERE container_count = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreRateByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []OffshoreRate
	for rows.Next() {
		var r OffshoreRate
		if err := rows.Scan(&r.RateNo, &r.OffshoreRef, &r.ContainerCount, &r.SurveyorRef, &r.Priority, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreRateByRateNo2 returns every offshore rate matching the rate no.
func (s *Store) FindOffshoreRateByRateNo2(ctx context.Context, rateNo string) ([]OffshoreRate, error) {
	const q = `SELECT rate_no, offshore_ref, container_count, surveyor_ref, priority, vessel_name
		FROM qnm.offshore_rate WHERE rate_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreRateByRateNo2: %w", err)
	}
	defer rows.Close()
	var out []OffshoreRate
	for rows.Next() {
		var r OffshoreRate
		if err := rows.Scan(&r.RateNo, &r.OffshoreRef, &r.ContainerCount, &r.SurveyorRef, &r.Priority, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreRateWithinTolerance3 extracts offshore rate once the treaty year rolls over.
func IsOffshoreRateWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsOffshoreRateWithinLimit3 flags offshore rate for the monthly bordereau.
func IsOffshoreRateWithinLimit3(amount float64, ceiling float64) bool {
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

