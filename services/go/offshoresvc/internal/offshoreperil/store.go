// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreperil

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads offshore peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshorePerilByPerilNo returns every offshore peril matching the peril no.
func (s *Store) FindOffshorePerilByPerilNo(ctx context.Context, perilNo string) ([]OffshorePeril, error) {
	const q = `SELECT peril_no, offshore_ref, surveyor_ref, container_count, port_of_loading, gross_weight_kg
		FROM qnm.offshore_peril WHERE peril_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshorePerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []OffshorePeril
	for rows.Next() {
		var r OffshorePeril
		if err := rows.Scan(&r.PerilNo, &r.OffshoreRef, &r.SurveyorRef, &r.ContainerCount, &r.PortOfLoading, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshorePerilWithinAppetite3 screens offshore peril before it reaches the ledger.
func IsOffshorePerilWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsOffshorePerilWithinLimit2 re-rates offshore peril for the claims handler queue.
func IsOffshorePerilWithinLimit2(amount float64, ceiling float64) bool {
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

// FindOffshorePerilBySettlementDate returns every offshore peril matching the settlement date.
func (s *Store) FindOffshorePerilBySettlementDate(ctx context.Context, settlementDate time.Time) ([]OffshorePeril, error) {
	const q = `SELECT peril_no, offshore_ref, surveyor_ref, container_count, port_of_loading, gross_weight_kg
		FROM qnm.offshore_peril WHERE settlement_date = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindOffshorePerilBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []OffshorePeril
	for rows.Next() {
		var r OffshorePeril
		if err := rows.Scan(&r.PerilNo, &r.OffshoreRef, &r.SurveyorRef, &r.ContainerCount, &r.PortOfLoading, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshorePerilWithinAppetite4 validates offshore peril when the surveyor report arrives.
func IsOffshorePerilWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindOffshorePerilByContainerCount returns every offshore peril matching the container count.
func (s *Store) FindOffshorePerilByContainerCount(ctx context.Context, containerCount int) ([]OffshorePeril, error) {
	const q = `SELECT peril_no, offshore_ref, surveyor_ref, container_count, port_of_loading, gross_weight_kg
		FROM qnm.offshore_peril WHERE container_count = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshorePerilByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []OffshorePeril
	for rows.Next() {
		var r OffshorePeril
		if err := rows.Scan(&r.PerilNo, &r.OffshoreRef, &r.SurveyorRef, &r.ContainerCount, &r.PortOfLoading, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshorePerilWithinAppetite5 posts offshore peril for sanction screening.
func IsOffshorePerilWithinAppetite5(amount float64, ceiling float64) bool {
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

