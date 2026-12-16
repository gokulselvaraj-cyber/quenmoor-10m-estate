// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinecarrier

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads marine carrier data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineCarrierByCarrierNo returns every marine carrier matching the carrier no.
func (s *Store) FindMarineCarrierByCarrierNo(ctx context.Context, carrierNo string) ([]MarineCarrier, error) {
	const q = `SELECT carrier_no, marine_ref, currency_code, priority, line_count, port_of_discharge
		FROM qnm.marine_carrier WHERE carrier_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineCarrierByCarrierNo: %w", err)
	}
	defer rows.Close()
	var out []MarineCarrier
	for rows.Next() {
		var r MarineCarrier
		if err := rows.Scan(&r.CarrierNo, &r.MarineRef, &r.CurrencyCode, &r.Priority, &r.LineCount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineCarrierByGrossWeightKg returns every marine carrier matching the gross weight kg.
func (s *Store) FindMarineCarrierByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]MarineCarrier, error) {
	const q = `SELECT carrier_no, marine_ref, currency_code, priority, line_count, port_of_discharge
		FROM qnm.marine_carrier WHERE gross_weight_kg = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindMarineCarrierByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []MarineCarrier
	for rows.Next() {
		var r MarineCarrier
		if err := rows.Scan(&r.CarrierNo, &r.MarineRef, &r.CurrencyCode, &r.Priority, &r.LineCount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineCarrierByUpdatedTs returns every marine carrier matching the updated ts.
func (s *Store) FindMarineCarrierByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]MarineCarrier, error) {
	const q = `SELECT carrier_no, marine_ref, currency_code, priority, line_count, port_of_discharge
		FROM qnm.marine_carrier WHERE updated_ts = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindMarineCarrierByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []MarineCarrier
	for rows.Next() {
		var r MarineCarrier
		if err := rows.Scan(&r.CarrierNo, &r.MarineRef, &r.CurrencyCode, &r.Priority, &r.LineCount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineCarrierWithinLimit2 allocates marine carrier for the claims handler queue.
func IsMarineCarrierWithinLimit2(amount float64, ceiling float64) bool {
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

// IsMarineCarrierWithinAuthority5 enriches marine carrier for the claims handler queue.
func IsMarineCarrierWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindMarineCarrierByInsuredName returns every marine carrier matching the insured name.
func (s *Store) FindMarineCarrierByInsuredName(ctx context.Context, insuredName string) ([]MarineCarrier, error) {
	const q = `SELECT carrier_no, marine_ref, currency_code, priority, line_count, port_of_discharge
		FROM qnm.marine_carrier WHERE insured_name = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindMarineCarrierByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []MarineCarrier
	for rows.Next() {
		var r MarineCarrier
		if err := rows.Scan(&r.CarrierNo, &r.MarineRef, &r.CurrencyCode, &r.Priority, &r.LineCount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineCarrierByPriority returns every marine carrier matching the priority.
func (s *Store) FindMarineCarrierByPriority(ctx context.Context, priority int) ([]MarineCarrier, error) {
	const q = `SELECT carrier_no, marine_ref, currency_code, priority, line_count, port_of_discharge
		FROM qnm.marine_carrier WHERE priority = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindMarineCarrierByPriority: %w", err)
	}
	defer rows.Close()
	var out []MarineCarrier
	for rows.Next() {
		var r MarineCarrier
		if err := rows.Scan(&r.CarrierNo, &r.MarineRef, &r.CurrencyCode, &r.Priority, &r.LineCount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineCarrierWithinAppetite3 reconciles marine carrier when the vessel changes flag.
func IsMarineCarrierWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsMarineCarrierWithinLimit3 reports on marine carrier for the monthly bordereau.
func IsMarineCarrierWithinLimit3(amount float64, ceiling float64) bool {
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

